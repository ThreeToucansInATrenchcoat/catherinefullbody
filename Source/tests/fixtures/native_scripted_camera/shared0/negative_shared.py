from pathlib import Path
import subprocess,sys,json
P=Path(__file__).parent;H=P/'native_scripted_boss_camera.h';original=H.read_bytes();t=H.read_text()
mutants={
 'generic-before-legacy':(' if(sc_legacy_key(owner,vt,night,floor,action,key))return 1;',' if(sc_branch0_key(owner,vt,night,floor,action,key))return 1;\n if(sc_legacy_key(owner,vt,night,floor,action,key))return 1;'),
 'missing-floor-token':('|((uint64_t)floor<<24)',''),
 'missing-phase5':('if(profiles[i].kind==13&&action==8&&LD32(owner+0x6b0)!=5)return 0;',''),
 'missing-kind':('LD32(owner+0x148)!=profiles[i].kind||',''),
 'wide-action':('||action>profiles[i].last_action',''),
 'missing-branch0':(' if(LD32(owner+0x1a8)!=0)return 0;',''),
 'desired-rearm':(' if(e&&(f->target&0xc000000000000000ull)==0xc000000000000000ull&&',' if(0&&e&&(f->target&0xc000000000000000ull)==0xc000000000000000ull&&'),
 'render-logical':('unsigned logical=catherine_timing_tick()&&e->tick_epoch!=epoch;','unsigned logical=e->tick_epoch!=epoch;')}
results={}
try:
 for name,(a,b)in mutants.items():
  if name=='missing-floor-token':
   start=t.index('static int sc_branch0_key(');end=t.index('static int sc_nonzero_key(',start);body=t[start:end];assert body.count(a)==1;a,b=body,body.replace(a,b)
  assert t.count(a)==1,(name,t.count(a));H.write_text(t.replace(a,b));(P/'common.exe').unlink(missing_ok=True);r=subprocess.run([sys.executable,str(P/'build_common.py')],cwd=P,capture_output=True,text=True);(P/('negative-'+name+'.log')).write_text(r.stdout+r.stderr);assert (P/'common.exe').exists(),(name,'compile/link failure cannot qualify');assert r.returncode!=0,name;runtime=(P/'run.log').read_text();assert (('assert' in runtime.lower() and 'fail' in runtime.lower()) or 'DEFAULT author mismatch' in runtime),(name,'not a controlled assertion');assert 'UNSUPPORTED' not in runtime and 'unqualified constant' not in runtime;results[name]={'rejected':True,'returncode':r.returncode,'tail':r.stderr[-1000:]}
finally:H.write_bytes(original)
(P/'negative-shared-result.json').write_text(json.dumps(results,indent=2)+'\n');print(json.dumps({'passed':True,'mutants':len(results),'header_restored':H.read_bytes()==original}))
