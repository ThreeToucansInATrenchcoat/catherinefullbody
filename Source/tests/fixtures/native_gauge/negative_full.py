from pathlib import Path
import shutil,subprocess,sys,json,time
D=Path(__file__).parent
mutants=[
 ('no-sdk-override','return result;','return original;'),
 ('post-counter-used','GaugeCurveInput current=ng.interval.pre;','GaugeCurveInput current=ng.interval.pre;current.counter++;'),
 ('ignore-generation-at-sink','if(ng.begin.frame!=catherine_announcement_frame_clock()||ng.begin.generation!=__atomic_load_n(&ng_generation,__ATOMIC_ACQUIRE))return original;','if(ng.begin.frame!=catherine_announcement_frame_clock())return original;'),
 ('missing-live-counter','LD32(o+0x3c)!=ng.interval.pre.counter+1','0'),
 ('missing-backend-fence','if(LD64(0x7000cc8098ull)!=0x70054f6928ull||LD64(0x7000cc80a0ull)!=0x70054efd38ull)return;','if(0)return;'),
 ('private-mxcsr-leak','_mm_setcsr(host);CATHERINE_GAUGE_PRIVATE_END();','/* removed restore */CATHERINE_GAUGE_PRIVATE_END();'),
 ('wrong-projection-axis','memcpy(pass?ng.sinks[role].native:ng.sinks[role].original,local+0x200-112+16,12);','memcpy(pass?ng.sinks[role].native:ng.sinks[role].original,local+0x200-112+20,12);')]
results=[]
for name,old,new in mutants:
 out=D/'compiled-negatives'/name;out.mkdir(parents=True,exist_ok=True)
 for p in D.iterdir():
  if p.is_file()and p.suffix in['.py','.cpp','.c','.h','.json']:shutil.copy2(p,out/p.name)
 shutil.copytree(D/'runtime',out/'runtime',dirs_exist_ok=True)
 hp=out/'native_gauge_curve.h';s=hp.read_text();assert s.count(old)==1,(name,s.count(old));hp.write_text(s.replace(old,new))
 r=subprocess.run([sys.executable,'build_full.py'],cwd=out,capture_output=True,text=True);(out/'negative.log').write_text(r.stdout+r.stderr)
 assert(out/'full.exe').exists()and(out/'full-run.log').exists(),('mutant didnotcompile',name,r.stderr[-1000:])
 log=(out/'full-run.log').read_text();assert r.returncode!=0 and any(t in log for t in['Assertion failed','NO BRIDGE']),('mutant survived orunexpectederror',name,log)
 results.append(dict(name=name,compiled=True,rejected=True,reason=log[-700:]))
(D/'negative-full-result.json').write_text(json.dumps(dict(passed=True,mutants=results),indent=2));print(json.dumps(results,indent=2))
