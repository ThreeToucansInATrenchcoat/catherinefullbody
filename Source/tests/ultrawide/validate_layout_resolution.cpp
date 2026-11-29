#include <cassert>
#include <cstdio>
#include <deque>
#include <utility>
#include <vector>
#include "ultrawide_layout.h"
#include "catherine_resolution_live.h"
#include "catherine_window_size.h"
#include "keyboard_mouse_policy.h"

static unsigned native_width=1280,native_height=720;
static bool black_bars=false;
extern "C" double catherine_forced_aspect_ratio(){return 0;}
extern "C" int catherine_black_bar_ultrawide_enabled(){return black_bars;}
static std::deque<int> outcomes;
static std::vector<std::pair<unsigned,unsigned>> reservations;
extern "C" unsigned catherine_internal_render_height() { return 720; }
extern "C" unsigned catherine_resolution_native_height() { return native_height; }
extern "C" unsigned catherine_resolution_native_width() { return native_width; }
extern "C" int catherine_resolution_drain() { return 1; }
extern "C" int catherine_resolution_heap_prepare(void*,unsigned h) {
    reservations.emplace_back(catherine_render_width_for_height(h),h);
    if(outcomes.empty())return 1;
    const int value=outcomes.front();outcomes.pop_front();return value;
}
extern "C" int catherine_resolution_heap_finish(void*,unsigned h) {
    return native_height==h && native_width==catherine_render_width_for_height(h);
}
static void finish_apply() {
    native_height=catherine_resolution_selected_height();
    native_width=catherine_render_width_for_height(native_height);
    catherine_resolution_after_apply(nullptr);
}
static void event() {
    for(unsigned attempts=0;attempts<10;++attempts)
        if(catherine_resolution_claim_event()) {
            if(catherine_resolution_before_apply(nullptr))finish_apply();
            return;
        }
    assert(false && "Pending resolution event was not claimable");
}
static void check(unsigned w,unsigned h,unsigned status=CATHERINE_RESOLUTION_APPLIED) {
    assert(native_width==w && native_height==h);
    assert(catherine_resolution_applied_width()==w && catherine_resolution_applied_height()==h);
    assert(catherine_resolution_status()==status);
}
int main() {
    for(auto display:{std::pair{1920u,1080u},{2560u,1440u},{3440u,1440u},{5120u,1440u},{3840u,2160u},{1080u,1920u}}){
        const auto automatic=catherine::window_client_size(display.first,display.second);
        assert(automatic.width==display.first*3/4);
        assert(std::fabs(double(automatic.width)/automatic.height-double(display.first)/display.second)<.002);
        for(unsigned h:{720u,1080u,1440u,2160u}){
            const auto preset=catherine::window_client_size(display.first,display.second,h);
            assert(preset.height==h && std::fabs(double(preset.width)/h-double(display.first)/display.second)<.002);
        }
    }
    for(unsigned mode:{1u,2u,3u}) {
        const auto window=catherine::window_client_size(3840,2160,0,mode);
        assert(window.width==2880);
        const double ratios[]{0,16.0/9.0,21.0/9.0,32.0/9.0};
        assert(std::fabs(double(window.width)/window.height-ratios[mode])<.002);
    }
    for(double ratio:{16.0/9.0,21.0/9.0,32.0/9.0}) {
        const double scale=std::min(3840.0/1920.0,(3840.0/ratio)/1080.0);
        const int x=int(1920+(1200-960)*scale),y=int(1080+(700-540)*scale);
        const auto point=nx::plat::content_pointer(x,y,3840,2160,ratio);
        assert(point.inside && std::abs(point.x-1200)<=1 && std::abs(point.y-700)<=1);
    }
    assert(!nx::plat::content_pointer(1920,400,3840,2160,32.0/9.0).inside);
    assert(nx::plat::content_pointer(1920,400,3840,2160).inside); // Full-client DEV canvas.
    using catherine::ultrawide::fit_picture;
    auto extremely_wide=fit_picture(2560,500,5760,1440);
    assert(extremely_wide.x==280 && extremely_wide.y==0 && extremely_wide.width==2000 && extremely_wide.height==500);
    auto portrait=fit_picture(1280,1024,1280,720);
    assert(portrait.x==0 && portrait.y==152 && portrait.width==1280 && portrait.height==720);
    for(auto size:{std::pair{2560u,720u},{2560u,650u}}){
        auto fit=fit_picture(size.first,size.second,size.second==720?5120:5671,1440);
        assert(fit.x==0 && fit.y==0 && fit.width==size.first && fit.height==size.second);
    }
    using catherine::ultrawide::hud_layout;
    for(float height:{720.f,1080.f,1440.f,2160.f}) {
        const float original=height*16.f/9.f;
        for(float aspect:{16.f/9.f,21.f/9.f,32.f/9.f,4.f}) {
            const float width=height*aspect;
            const auto left=hud_layout(width,height,0,width*.2f);
            const auto right=hud_layout(width,height,width*.8f,width);
            const auto center=hud_layout(width,height,width*.4f,width*.6f);
            assert(std::fabs(left.width-original)<.001f && left.x==0);
            assert(std::fabs(right.x+right.width-width)<.001f);
            assert(std::fabs(center.x+center.width*.5f-width*.5f)<.001f);
            // The same original pixel offset and glyph width at every aspect.
            const float scale=left.width/width;
            assert(std::fabs((width*.1f)*scale-original*.1f)<.001f);
        }
    }
    assert(catherine_resolution_window_width(720,2520,1080)==1680);
    assert(catherine_resolution_window_width(1440,3440,1440)==3440);
    assert(catherine_resolution_window_width(1080,1920,1080)==1920);
    assert(catherine_resolution_window_width(1080,1600,1200)==1920);
    assert(catherine_resolution_window_width(1080,99999,1)==4320);
    assert(!catherine_resolution_request_size(0,720));
    assert(!catherine_resolution_request_size(1280,721));
    assert(!catherine_resolution_request_size(1279,720));
    assert(!catherine_resolution_request_size(99999,720));
    assert(catherine_resolution_request_size(1280,720)); event(); check(1280,720);
    assert(reservations.empty()); // Matching startup dimensions do not tear down targets.
    catherine_resolution_request_size(1680,720); event(); check(1680,720);
    assert((reservations.back()==std::pair<unsigned,unsigned>(1680,720)));
    catherine_resolution_request_size(1280,720); event(); check(1280,720);
    // A queued resize cannot change the dimensions of an in-progress reservation.
    const auto first=catherine_resolution_request_size(2520,1080);
    assert(catherine_resolution_claim_event());
    const auto second=catherine_resolution_request_size(3440,1440);
    assert(second>first && catherine_resolution_before_apply(nullptr));
    assert(catherine_resolution_selected_height()==1080 && catherine_render_width_for_height(1080)==2520);
    finish_apply(); check(2520,1080,CATHERINE_RESOLUTION_PENDING);
    assert(catherine_resolution_completed_generation()==first);
    event(); check(3440,1440);
    // Capacity pressure stages a smaller target set, then restores BOTH dimensions
    // if the requested allocation cannot be made after the bounded retry period.
    outcomes.push_back(0);outcomes.push_back(1);
    catherine_resolution_request_size(5040,2160);event();check(1680,720,CATHERINE_RESOLUTION_APPLYING);
    for(unsigned i=0;i<16;++i)outcomes.push_back(0);
    for(unsigned i=0;i<16;++i)event();
    event();check(3440,1440,CATHERINE_RESOLUTION_REJECTED);
    assert(outcomes.empty());
    // A rejected preflight retains the old targets without entering destruction.
    outcomes.push_back(-1);catherine_resolution_request_size(1680,720);event();check(3440,1440,CATHERINE_RESOLUTION_REJECTED);
    catherine_resolution_request_size(2560,1440);event();check(2560,1440);
    catherine_resolution_request(1080);event();check(1920,1080);
    uint64_t view=0;
    catherine_resolution_track_camera(101,201,1280,720);
    assert(catherine_resolution_camera_scale(201,1280,720,&view)==1.0f && view==101);
    assert(std::fabs(catherine_resolution_camera_scale(201,1680,720,&view)-1.3125f)<.000001f);
    assert(catherine_resolution_camera_scale(201,1680,720,&view)==1.0f);
    assert(catherine_resolution_camera_scale(201,3360,1440,&view)==1.0f);
    assert(std::fabs(catherine_resolution_camera_scale(201,2560,1440,&view)-1.f/1.3125f)<.000001f);
    catherine_resolution_forget_camera(201);
    assert(catherine_resolution_camera_scale(201,1680,720,&view)==1.0f);
    catherine_resolution_track_camera(102,201,1680,720);
    assert(catherine_resolution_camera_scale(201,1680,720,&view)==1.0f && view==102);
    black_bars=true;
    for(unsigned h:{720u,1080u,1440u,2160u}) {
        assert(catherine_resolution_window_width(h,h*32/9,h)==h*16/9);
        assert(catherine_render_width_for_height(h)==h*16/9);
    }
    catherine_resolution_request_size(2560,720);event();check(1280,720);
    catherine_resolution_request_size(5120,1440);event();check(2560,1440);
    using catherine::ultrawide::widescreen_picture;
    for(auto size:std::vector<std::pair<unsigned,unsigned>>{{1280,720},{1680,720},{2560,720},{3440,1440},{5120,1440}}) {
        auto on=widescreen_picture(size.first,size.second,true);
        auto off=widescreen_picture(size.first,size.second,false);
        assert(on.width==size.second*16/9 && on.height==size.second && on.x==(size.first-on.width)/2 && !on.y);
        assert(!off.x&&!off.y&&off.width==size.first&&off.height==size.second);
    }
    black_bars=false;
    assert(catherine_resolution_window_width(720,2560,720)==2560);
    // Supersampling can cross the old 2160-line ceiling, then return through
    // the same transaction without losing the previous picture dimensions.
    catherine_resolution_request_size(7680,4320);event();check(7680,4320);
    outcomes.push_back(-1);
    catherine_resolution_request_size(10240,4320);event();check(7680,4320,CATHERINE_RESOLUTION_REJECTED);
    catherine_resolution_request_size(5120,2880);event();check(5120,2880);
    catherine_resolution_request_size(3840,2160);event();check(3840,2160);
    std::puts("PASS: black-bar mode forces native 16:9 at every height and fits centered; default remains ultrawide");
    std::puts("PASS: HUD edge anchoring and scale; 16:9 identity; same-height aspect changes; queued resize isolation; staged allocation and full-dimension rollback");
}
