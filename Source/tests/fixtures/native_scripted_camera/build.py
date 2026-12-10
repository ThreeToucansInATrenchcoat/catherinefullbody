from pathlib import Path
import json,subprocess,hashlib,os
D=Path(__file__).parent;conf=json.loads((D/'build-config.json').read_text());R=Path(conf['root']);cc=conf['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++')
def run(args,name):
 c=subprocess.run(args,capture_output=True,text=True);(D/(name+'.log')).write_text(c.stdout+c.stderr);assert c.returncode==0,(name,c.stdout[-600:],c.stderr[-1200:]);return c
run([cc,'-std=c11','-O2','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-Dcatherine_timing_tick=actual_timing_tick','-Dcatherine_announcement_frame_clock=actual_frame_clock','-c',str(D/'publisher.c'),'-o',str(D/'publisher.obj')],'publisher')
cb=(D/'original.c').read_text();helper=(D/'original_helper.c').read_text()
candidate=(D/'candidate.c').read_text()if(D/'candidate.c').exists()else cb
header='\n#include \"native_scripted_boss_camera.h\"\n'+(D/'decision-proxy.cpp').read_text()
prefix=(D/'neutral_prefix.cpp').read_text().replace('rodata[0x90000]','rodata[0x100000]').replace('p<0x70007a0000ull','p<0x7000810000ull');prefix=prefix.replace('static unsigned high=0,tick=1,legacy=0,layout=2,native_on=1;','static unsigned high=0,tick=1,legacy=0,layout=2,native_on=1;\nextern "C" unsigned actual_timing_tick(void);\nextern "C" int catherine_native_presentation_enabled(void){return native_on;}')
prefix=prefix.replace('unsigned catherine_timing_tick(void){','extern \"C\" unsigned catherine_timing_tick(void){').replace('int catherine_high_refresh_active(void){','extern \"C\" int catherine_high_refresh_active(void){')
prefix=prefix.replace('void f_700007fa00(Cpu*){ledger.push_back(16);}','static uint32_t sink_eye[8],sink_target[3];\nvoid f_700007fa00_real(Cpu*);void f_700007fa00(Cpu*c){ledger.push_back(16);memcpy(sink_eye,(const void*)(uintptr_t)c->x[1],32);f_700007fa00_real(c);}')
prefix=prefix.replace('void f_700007fb80(Cpu*){ledger.push_back(17);}','void f_700007fb80_real(Cpu*);void f_700007fb80(Cpu*c){ledger.push_back(17);memcpy(sink_target,component+0x2d0,12);f_700007fb80_real(c);}')
prefix+='\nstatic uintptr_t scripted_tiny,scripted_forbidden;static unsigned scripted_guest_accesses;extern \"C\" unsigned char* scripted_fixture_mem(uint64_t p){++scripted_guest_accesses;if(scripted_forbidden&&(p==scripted_forbidden||p==scripted_forbidden+8)){fputs("forbidden-Class13-offset\\n",stderr);abort();}if(scripted_tiny&&p>=scripted_tiny+8&&p<scripted_tiny+0x800){fputs("tiny-object-depth\\n",stderr);abort();}return mem(p); }\n'
base=prefix+(D/'gauge-disabled-include.cpp').read_text()+'\n#include "native_camera_neutral.h"\n'+header+helper+'\n'+cb.replace('void f_7000196850(','void f_original(',1)+'\n'+candidate.replace('void f_7000196850(','void f_candidate(',1)+'\nstatic void load_constants(){for(auto &k:test_constants)memcpy(rodata+k.address-0x7000710000ull,k.bytes,16);}\n'
base+='\nextern \"C\" uint64_t catherine_scripted_boss_camera_generation(void){return catherine_boss_camera_generation();}\n'
sink_names=['70002e8ad0','70002e8b30','700008ace0','700008b1b0','700007fb60','70002d6370','70002f3a50','700007fb80','700007ff50','700007fa00']
sinks='\n'.join('void f_'+n+'(Cpu*);'for n in sink_names)+'\nvoid catherine_qa_native_camera(Cpu*){}\nvoid f_70005c8290(Cpu*){fputs(\"unexpected nonfinite sqrt fallback\\n\",stderr);abort();}\n'
for n in sink_names:
 body=(D/(n+'.sink.c')).read_text()
 if n in ('700007fa00','700007fb80','70002d6370'):body=body.replace('void f_'+n+'(','void f_'+n+'_real(',1)
 sinks+=body+'\n'
sinks+='\nvoid f_70002d6370(Cpu*c){uint32_t expected[16];memcpy(expected,(const void*)(uintptr_t)c->x[1],64);uint64_t target=c->x[0];f_70002d6370_real(c);assert(!memcmp(expected,(const void*)(uintptr_t)(target+0x20),64));++matrix_sink_checks;}\n'
actions=(D/'action8-original.c').read_text().replace('void f_7000192dd0(','void f_action8_original(',1)+'\n'+(D/'action8-candidate.c').read_text().replace('void f_7000192dd0(','void f_action8_candidate(',1)
four='\n'.join((D/(n+'.original.c')).read_text().replace('void f_7000'+n+'(','void f_original_'+n+'(',1)+'\n'+(D/(n+'.candidate.c')).read_text().replace('void f_7000'+n+'(','void f_candidate_'+n+'(',1)for n in ['188fa0','18a880','18bd10','18d1d0'])
code=base+'\n'+sinks+'\n'+(D/'real-disabled-hooks.cpp').read_text()+'\n'+(D/'action-services.cpp').read_text()+'\n'+actions+'\n'+four+'\n'+(D/'cases.cpp').read_text();(D/'actual.cpp').write_text(code)
args=[cxx,'-std=c++20','-O2','-ffp-contract=off','-march=x86-64-v3','-fno-strict-aliasing']
for p in ['Source/imports/base/dev-start/runtime-nofn','Source/imports/base/guest-timing/include','Source/native-motion','Source/imports/timing-audit/frame-advance-audit-2026-11-20/boss-camera-presentation-proposal-1795286701673929800']:args+=['-I'+str(R/p)]
run([cc,'-std=c11','-O2','-ffp-contract=off','-march=x86-64-v3','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-Dcatherine_scripted_boss_camera_finish=scripted_real_finish','-c',str(D/'storage.c'),'-o',str(D/'storage.obj')],'storage')
run(args+[str(D/'actual.cpp'),str(D/'publisher.obj'),str(D/'storage.obj'),'-o',str(D/'actual.exe')],'compile')
os.environ.update({k:'0'for k in ['CATHERINE_QA_NATIVE_ACTORS','CATHERINE_QA_NATIVE_BOSS_EVENTS','CATHERINE_NATIVE_ENVIRONMENT']});c=run([str(D/'actual.exe')],'run');print(c.stdout);print(c.stderr)
