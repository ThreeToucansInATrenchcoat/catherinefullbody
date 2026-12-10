from pathlib import Path
import subprocess,shutil,json,sys,time
D=Path(__file__).resolve().parent
H="native_boss_feedback_split.candidate.h"
mutants=[
 ("missing-timer-target-fence",H,"&&s->target==b->target", ""),
 ("missing-App-type-fence",H,"!app||LD64(app)!=LD64(0x7000cc9f80ULL)+16", "!app"),
 ("missing-time-finite-fence",H,"if(da>=0x7f800000u||na>=0x7f800000u||(da&&da<0x800000u)||(na&&na<0x800000u))return 0;", ""),
 ("missing-epoch-fence",H,"!(frame>>32)||", ""),
 ("missing-current","70001aab80.candidate.c"," c->v[8]=fixture_bf_current(c,x19,x21,native_caller,VS32(8));",""),
 ("missing-note","70001aab80.candidate.c","fixture_bf_note(c,x19,x21,native_caller,native_current,native_target,native_gain,VS32(8));","(void)native_have;"),
 ("missing-shader","700008c0a0.candidate.c","fixture_bf_consumer_bits(c,x19,catherine_native_task_filter_shader_bits_qa(c,x19,VS32(0)))","catherine_native_task_filter_shader_bits_qa(c,x19,VS32(0))"),
 ("missing-lifecycle","70001aaa60.candidate.c","    catherine_native_boss_feedback_reset(c->x[0]);", ""),
 ("duplicate-frame",H,"if(b.epoch!=s->epoch){s->epoch=b.epoch;", "if(1){s->epoch=b.epoch;"),
 ("zero-time-advances",H,"(double)bf_float(b.dt)*30.","(double)bf_float(b.dt?b.dt:0x3c888889u)*30."),
 ("legacy-admission",H,"&&!(LD8(0x7000d06360ULL)&1)",""),
 ("source-input-fence",H,"||original!=s->post_bits", ""),
 ("shader-writer-fence",H,"||LD32(effect+0x40)!=s->post_bits||original!=s->post_bits", ""),
 ("world-vt-fence",H,"if(!world||LD64(world)!=vt)return 0;", "if(!world)return 0;"),
 ("task-vt-fence",H,"||LD64(task)!=LD64(0x7000ccb638ULL)+16", ""),
 ("owner-vt-fence",H,"||LD64(owner)!=LD64(0x7000ccb200ULL)+16", ""),
 ("effect-vt-fence",H,"||LD64(effect)!=0x70009f5b38ULL", ""),
 ("stage-vt-fence",H,"if(!stage||LD64(stage)!=vt)return 0;", "if(!stage)return 0;"),
 ("fractional-weight",H,"float w=(float)(-expm1(log1p(-gain)*p)/gain);", "float w=(float)p;"),
]
runroot=D/("negative-runs-"+str(time.time_ns()));runroot.mkdir()
rows=[]
for name,file,old,new in mutants:
 out=runroot/name;out.mkdir(parents=True,exist_ok=False)
 for f in D.iterdir():
  if f.is_file() and (f.suffix!='.bin' or f.name=='numeric-constants.bin') and (f.suffix in (".h",".c",".cpp",".inc",".json",".bin") or f.name=="build.py") and f.name not in ("constants.bin","packets.bin"):
   shutil.copy2(f,out/f.name)
 p=out/file;s=p.read_text();assert old in s,(name,file);p.write_text(s.replace(old,new))
 t=time.time();r=subprocess.run([sys.executable,str(out/"build.py")],capture_output=True,text=True,timeout=40);(out/"negative.log").write_text(r.stdout+r.stderr)
 assert (out/"fixture.exe").exists(),(name,"not a valid compiled runtime mutant",r.stderr)
 assert r.returncode!=0,(name,"mutation escaped")
 row={"name":name,"compiled":True,"rejected":True,"seconds":time.time()-t,"runtime_log":str(out/"run.log")};rows.append(row);print(name,"REJECTED",flush=True)
(D/"negative-controls-result.json").write_text(json.dumps({"passed":True,"controls":rows},indent=2));print("PASS",len(rows))
