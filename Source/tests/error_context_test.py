"""Check crash context and the actual applied-settings publisher without game assets."""
from pathlib import Path
import json,subprocess
R=Path(__file__).resolve().parents[2];D=R/'Build/error-context-tests';D.mkdir(exist_ok=True)
source=(R/'Source/imports/base/guest-timing/catherine_refresh.cpp').read_text()
publisher=source[source.index('    void publish_error_context() const {'):source.index('\n    void publish_rates()')]
fixture=r'''
#include "catherine_settings_win.h"
struct SettingsFixture {
    catherine::HostSettings values,active_graphics;
    std::atomic<int> effective{60},effective_movie{0},internal_height{720},language{0};
    int aspect_ratio=0;
'''+publisher+r'''
};
void test_settings_snapshot(){
    using namespace catherine::error_context;
    SettingsFixture state;state.values.anti_aliasing=2;state.values.shadow_resolution=4096;
    state.active_graphics=state.values;state.publish_error_context();Graphics read{};assert(snapshot(read));
    assert(read[AntiAliasing]==2&&read[ShadowResolution]==4096&&!read[GraphicsPending]);
    state.values.anti_aliasing=5;state.values.shadow_resolution=8192;state.publish_error_context();assert(snapshot(read));
    assert(read[AntiAliasing]==2&&read[ShadowResolution]==4096&&read[GraphicsPending]);
    catherine::copy_graphics_settings(state.active_graphics,state.values);state.publish_error_context();assert(snapshot(read));
    assert(read[AntiAliasing]==5&&read[ShadowResolution]==8192&&!read[GraphicsPending]);
    puts("Actual settings publication distinguishes applied graphics from an unapplied draft");
}
'''
s=(R/'Source/tests/error_context_test.cpp').read_text().replace('int main(){',fixture+'\nint main(){',1).replace('assert(accepted>0);printf','assert(accepted>0);test_settings_snapshot();printf',1)
cpp=D/'context.cpp';cpp.write_text(s);m=json.loads((R/'Source/build-manifest.json').read_text());recipe=next(u['command']for u in m['units']if u['id']==251)
subprocess.run([m['linker'],'-std=c++20','-O2','-march=x86-64-v2','-mavx','-mno-avx2','-mno-fma','-DNOMINMAX','-I'+str(R/'Source/tests'),*[a for a in recipe if a.startswith('-I')],str(cpp),'-o',str(D/'context.exe')],check=True)
subprocess.run([str(D/'context.exe')],check=True)
