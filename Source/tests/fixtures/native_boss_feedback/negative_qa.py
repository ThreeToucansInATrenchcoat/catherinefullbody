from pathlib import Path
import sys,subprocess,shutil,time,json,os
D=Path(__file__).resolve().parent;root=D/('qa-negative-'+str(time.time_ns()));root.mkdir()
mutants=[('missing-producer','70001aab80.candidate.c','fixture_qa_bf_note(c,x19,x21,native_caller,native_current,native_target,native_gain,VS32(8));',''),('missing-color-gain','native_boss_feedback_qa.candidate.h','if(!bfqa_enabled())return result;bfqa_color_valid=0;','return result;bfqa_color_valid=0;'),('missing-color-sink','70001aab80.candidate.c','fixture_qa_color_sink(c,native_color_block,native_color_model,sp_+8,0x70001ab298ULL,native_color_dirty);',''),('missing-packet','700008c0a0.candidate.c','fixture_qa_bf_packet(c,x19,sp_);',''),('early-packet','700008c0a0.candidate.c','    fixture_qa_bf_packet(c,x19,sp_);','')]
env=os.environ.copy();env['CATHERINE_QA_NATIVE_BOSS_FEEDBACK']='0'
r=subprocess.run([sys.executable,str(D/'test_qa.py')],cwd=D,env=env,capture_output=True,text=True,timeout=60);assert not r.returncode,('baseline must pass',r.stdout,r.stderr)
results=[]
for name,file,old,new in mutants:
 out=root/name;out.mkdir()
 for p in D.iterdir():
  if p.is_file()and(p.suffix!='.bin'or p.name=='numeric-constants.bin')and p.suffix in('.c','.h','.cpp','.inc','.py','.bin')and p.name not in('packets.bin','decision-packets.bin')and not p.name.startswith('decision-'):shutil.copy2(p,out/p.name)
 p=out/file;s=p.read_text();assert old in s;s=s.replace(old,new)
 if name=='early-packet':
  marker='{ uint64_t ea = sp_ + 0x18ull; ST8(ea, 0u); }';assert marker in s;s=s.replace(marker,marker+'\n    fixture_qa_bf_packet(c,x19,sp_);')
 p.write_text(s);env=os.environ.copy();env['CATHERINE_QA_NATIVE_BOSS_FEEDBACK']='0'
 r=subprocess.run([sys.executable,str(out/'build.py')],cwd=out,env=env,capture_output=True,text=True,timeout=60);(out/'build-run.log').write_text(r.stdout+r.stderr);assert not r.returncode,(name,r.stdout,r.stderr)
 r=subprocess.run([sys.executable,str(out/'test_qa.py')],cwd=out,env=env,capture_output=True,text=True,timeout=60);(out/'negative.log').write_text(r.stdout+r.stderr);assert r.returncode,name;results.append({'name':name,'compiled':True,'rejected':True});print(name,'REJECTED',flush=True)
(D/'qa-negative-result.json').write_text(json.dumps({'passed':True,'controls':results},indent=2))
