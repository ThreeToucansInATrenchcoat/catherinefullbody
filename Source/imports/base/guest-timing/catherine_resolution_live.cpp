#include "catherine_resolution_live.h"
#include "catherine_refresh.h"
#include <atomic>
#include <mutex>
#include <cstdlib>
#include <cstdio>
#include <unordered_map>
extern "C" unsigned catherine_internal_render_height(void);
namespace {
struct State {
    std::mutex lock;
    uint64_t issued=0, desired_generation=0, completed=0;
    unsigned desired_height=0, desired_width=0, applied=0, applied_width=0, status=CATHERINE_RESOLUTION_IDLE;
    bool claimed=false;
    std::atomic<bool> pending{false};
};
State& state() { static State s; return s; }
enum class Phase { Direct, AwaitDesired, Restore };
struct Transaction {
    uint64_t generation=0;
    unsigned desired=0, desired_width=0, previous=0, previous_width=0, step=0, step_width=0, attempts=0, cooldown=0;
    Phase phase=Phase::Direct;
    bool applying=false, event_ready=false;
};
thread_local Transaction tx;
void trace(const char* event,unsigned height=0) {
    if (catherine_resolution_trace_enabled())
        std::fprintf(stderr,"LiveResolution event=%s generation=%llu desired=%u previous=%u height=%u phase=%u attempt=%u\n",
            event,(unsigned long long)tx.generation,tx.desired,tx.previous,height,unsigned(tx.phase),tx.attempts);
}
bool valid(unsigned h) { return h==720 || h==1080 || h==1440 || h==2160 || h==2880 || h==4320; }
bool valid_size(unsigned w,unsigned h) { return valid(h) && w*9ull>=h*16ull && w<=h*4ull; }
unsigned scale_width(unsigned height,unsigned width,unsigned reference_height) {
    return unsigned((uint64_t(height)*width+reference_height/2)/reference_height);
}
// An explicit INI picture aspect wins over the optional isolated-test override.
// Auto selects its aspect from the actual client area.
double test_aspect() {
    static const double aspect=[] {
        const double configured=catherine_forced_aspect_ratio();
        if(configured)return configured;
        const char* e=std::getenv("CATHERINE_RENDER_ASPECT");
        unsigned w=0,h=0;
        return e && std::sscanf(e,"%u:%u",&w,&h)==2 && h && w*9ull>h*16ull && w<=h*4ull
            ? double(w)/h : 0.0;
    }();
    return aspect;
}
void complete(bool success) {
    trace(success ? "applied" : "rejected",catherine_resolution_applied_height());
    auto& s=state(); std::lock_guard guard(s.lock);
    s.completed=tx.generation; s.claimed=false;
    const bool pending=s.desired_generation>s.completed;
    s.status=pending ? CATHERINE_RESOLUTION_PENDING :
        (success ? CATHERINE_RESOLUTION_APPLIED : CATHERINE_RESOLUTION_REJECTED);
    s.pending.store(pending,std::memory_order_release); tx={};
}
void set_applied(unsigned w,unsigned h) { auto& s=state(); std::lock_guard guard(s.lock); s.applied=h; s.applied_width=w; }
void later() { tx.event_ready=false; tx.cooldown=3; }
}
extern "C" uint64_t catherine_resolution_request(unsigned h) {
    return catherine_resolution_request_size(catherine_render_width_for_height(h),h);
}
extern "C" uint64_t catherine_resolution_request_size(unsigned w,unsigned h) {
    if (!valid_size(w,h)) return 0;
    if(catherine_black_bar_ultrawide_enabled())w=unsigned(uint64_t(h)*16/9);
    auto& s=state(); std::lock_guard guard(s.lock);
    s.desired_height=h; s.desired_width=w; s.desired_generation=++s.issued;
    if (!s.claimed) s.status=CATHERINE_RESOLUTION_PENDING;
    s.pending.store(true,std::memory_order_release);
    if (catherine_resolution_trace_enabled())
        std::fprintf(stderr,"LiveResolution event=request generation=%llu width=%u height=%u\n",(unsigned long long)s.issued,w,h);
    return s.issued;
}
extern "C" unsigned catherine_resolution_applied_height(void) {
    auto& s=state(); std::lock_guard guard(s.lock);
    return s.applied ? s.applied : catherine_internal_render_height();
}
extern "C" unsigned catherine_resolution_applied_width(void) {
    if(catherine_black_bar_ultrawide_enabled())return unsigned(uint64_t(catherine_resolution_applied_height())*16/9);
    auto& s=state(); std::lock_guard guard(s.lock);
    if(s.applied_width) return s.applied_width;
    const unsigned h=s.applied?s.applied:catherine_internal_render_height();
    return h?unsigned(h*(test_aspect()?test_aspect():16.0/9.0)+0.5):0;
}
extern "C" unsigned catherine_resolution_status(void) {
    auto& s=state(); std::lock_guard guard(s.lock); return s.status;
}
extern "C" uint64_t catherine_resolution_completed_generation(void) {
    auto& s=state(); std::lock_guard guard(s.lock); return s.completed;
}
extern "C" int catherine_resolution_claim_event(void) {
    if (tx.generation) {
        if (tx.applying || tx.event_ready) return 0;
        if (tx.cooldown) { --tx.cooldown; return 0; }
        tx.event_ready=true; return 1;
    }
    auto& s=state();
    if (!s.pending.load(std::memory_order_acquire)) return 0;
    std::lock_guard guard(s.lock);
    if (s.claimed || s.desired_generation<=s.completed) return 0;
    tx.generation=s.desired_generation; tx.desired=s.desired_height; tx.desired_width=s.desired_width;
    tx.previous=s.applied; tx.previous_width=s.applied_width;
    tx.event_ready=true; s.claimed=true; s.status=CATHERINE_RESOLUTION_APPLYING;
    s.pending.store(false,std::memory_order_release); trace("claim",tx.desired); return 1;
}
extern "C" int catherine_resolution_before_apply(void *cpu) {
    if (!tx.event_ready) return 1; // Original applet event, not our claimed event.
    if (!valid(tx.previous) || !tx.previous_width) {
        tx.previous=catherine_resolution_native_height();
        tx.previous_width=catherine_resolution_native_width();
        if (valid_size(tx.previous_width,tx.previous)) set_applied(tx.previous_width,tx.previous);
    }
    if (tx.phase==Phase::Direct && tx.desired==tx.previous && tx.desired_width==tx.previous_width) { complete(true); return 0; }
    if (!valid_size(tx.previous_width,tx.previous) || !catherine_resolution_drain()) { complete(false); return 0; }
    if (tx.phase==Phase::Direct) {
        trace("reserve",tx.desired);
        tx.step=tx.desired; tx.step_width=tx.desired_width;
        int r=catherine_resolution_heap_prepare(cpu,tx.desired);
        if (r==1) { tx.applying=true; return 1; }
        if (r<0) { complete(false); return 0; }
        // All smaller backing is reserved before touching old targets. Normal
        // native deferred destruction continues over subsequent guest frames.
        if (tx.previous!=720 && tx.desired!=720) {
            tx.step=720; tx.step_width=scale_width(720,tx.desired_width,tx.desired);
            if(catherine_resolution_heap_prepare(cpu,720)==1) {
                trace("stage720",720);
                tx.applying=true; return 1;
            }
        }
        // A preceding change may have left deferred target releases in flight.
        tx.phase=Phase::AwaitDesired; later(); return 0;
    }
    unsigned target=tx.phase==Phase::Restore ? tx.previous : tx.desired;
    trace("retry-reserve",target);
    tx.step=target; tx.step_width=tx.phase==Phase::Restore?tx.previous_width:tx.desired_width;
    int r=catherine_resolution_heap_prepare(cpu,target);
    if (r==1) { tx.applying=true; return 1; }
    if (r<0 || ++tx.attempts>=16) {
        if (tx.phase==Phase::Restore || (tx.previous==catherine_resolution_applied_height() && tx.previous_width==catherine_resolution_applied_width())) {
            complete(false); return 0; // Retain the last successfully constructed set.
        }
        tx.phase=Phase::Restore; tx.attempts=0;
        trace("restore",tx.previous);
    }
    later(); return 0;
}
extern "C" void catherine_resolution_after_apply(void *cpu) {
    if (!tx.event_ready) return;
    // A post-destruction ABI mismatch cannot be repaired by restoring a setting.
    if (!tx.applying || !catherine_resolution_heap_finish(cpu,tx.step)) std::abort();
    set_applied(tx.step_width,tx.step); tx.applying=false;
    trace("verified",tx.step);
    if (tx.step==tx.desired && tx.step_width==tx.desired_width) { complete(true); return; }
    if (tx.phase==Phase::Restore) { complete(false); return; }
    tx.phase=Phase::AwaitDesired; tx.attempts=0; later();
}
extern "C" unsigned catherine_resolution_selected_height(void) {
    return tx.applying ? tx.step : catherine_resolution_applied_height();
}
extern "C" int catherine_resolution_trace_enabled(void) {
    static const bool enabled=[] { const char *e=std::getenv("NX_RESOLUTION_TRACE"); return e && e[0]=='1'; }();
    return enabled;
}

extern "C" unsigned catherine_render_width_for_height(unsigned height) {
    if(catherine_black_bar_ultrawide_enabled())return unsigned(uint64_t(height)*16/9);
    if(tx.generation && tx.step && tx.step_width) return scale_width(height,tx.step_width,tx.step);
    auto& s=state(); std::lock_guard guard(s.lock);
    if(s.applied && s.applied_width) return scale_width(height,s.applied_width,s.applied);
    if(s.desired_height && s.desired_width) return scale_width(height,s.desired_width,s.desired_height);
    return unsigned(height*(test_aspect()?test_aspect():16.0/9.0)+0.5);
}
extern "C" unsigned catherine_resolution_window_width(unsigned height,unsigned width,unsigned client_height) {
    if(catherine_black_bar_ultrawide_enabled())return unsigned(uint64_t(height)*16/9);
    const double aspect=test_aspect()?test_aspect():client_height?double(width)/client_height:16.0/9.0;
    const double bounded=aspect<16.0/9.0?16.0/9.0:aspect>4.0?4.0:aspect;
    return unsigned(height*bounded+0.5);
}

namespace {
struct WindowCamera {uint64_t view;unsigned width,height;};
struct WindowCameras {std::mutex lock;std::unordered_map<uint64_t,WindowCamera> values;};
WindowCameras& window_cameras(){static WindowCameras cameras;return cameras;}
}
extern "C" void catherine_resolution_track_camera(uint64_t view,uint64_t camera,unsigned w,unsigned h) {
    if(!view || !camera || !w || !h)return;
    auto& cameras=window_cameras();std::lock_guard guard(cameras.lock);
    cameras.values[camera]={view,w,h};
}
extern "C" void catherine_resolution_forget_camera(uint64_t camera) {
    auto& cameras=window_cameras();std::lock_guard guard(cameras.lock);cameras.values.erase(camera);
}
extern "C" float catherine_resolution_camera_scale(uint64_t camera,unsigned w,unsigned h,uint64_t* view) {
    if(!view || !w || !h)return 1.0f;
    auto& cameras=window_cameras();std::lock_guard guard(cameras.lock);
    auto found=cameras.values.find(camera);if(found==cameras.values.end())return 1.0f;
    auto& previous=found->second;*view=previous.view;
    if(uint64_t(w)*previous.height==uint64_t(previous.width)*h) {previous.width=w;previous.height=h;return 1.0f;}
    const float scale=float(double(w)*previous.height/(double(h)*previous.width));
    previous.width=w;previous.height=h;return scale;
}
