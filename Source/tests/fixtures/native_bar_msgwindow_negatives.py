from pathlib import Path
import json,os,subprocess,re,shutil,sys

def check(R,D):
 F=D/'fixture';M=json.loads((R/'Source/build-manifest.json').read_text());cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');base=(F/'fixture.cpp').read_text();header=(F/'qa_bar_msgwindow.h').read_text();sys.path.insert(0,str(D));from bar296_reader import analyze,Fatal
 flags=['-O2','-ffp-contract=off','-march=x86-64-v3','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include')]
 env=os.environ.copy();env.update(CATHERINE_QA_BAR_MSGWINDOW='1',CATHERINE_QA_STAGE_ALPHA='0',CATHERINE_QA_NATIVE_STAGE_ALPHA='0',CATHERINE_QA_LOAD_ICON='0',BAR_SMALL='1');results=[]
 def compile_case(name,cpp,h,scope):
  out=D/'mutants'/name;out.mkdir(parents=True,exist_ok=True)
  for p in F.glob('*.h'):shutil.copyfile(p,out/p.name)
  shutil.copyfile(F/'native_bar_mode0_disabled.c',out/'native_bar_mode0_disabled.c')
  shutil.copyfile(F/'native_bar_alt_disabled.c',out/'native_bar_alt_disabled.c')
  (out/'qa_bar_msgwindow.h').write_text(h);(out/'fixture.cpp').write_text(cpp);shutil.copyfile(F/'storage.c',out/'storage.c')
  def command(cmd,log):
   p=subprocess.run(cmd,cwd=out,capture_output=True,text=True);(out/log).write_text(p.stdout+p.stderr);assert p.returncode==0,(name,log,p.stderr[-2000:])
  storage=F/'storage.obj'
  if h!=header:storage=out/'storage.obj';command([cc,*flags,'-I'+str(out),'-std=c11','-c',str(out/'storage.c'),'-o',str(storage)],'storage.log')
  command([cxx,*flags,'-I'+str(out),'-std=c++20',str(out/'fixture.cpp'),str(storage),str(F/'publisher.obj'),'-o',str(out/'fixture.exe')],'compile.log')
  p=subprocess.run([str(out/'fixture.exe')],env=env|scope,cwd=out,capture_output=True,text=True);(out/'run.log').write_text(p.stdout+p.stderr)
  rejected=p.returncode!=0
  if not rejected:
   try:analyze((out/'bar296.bin').read_bytes())
   except Fatal:rejected=True
  assert rejected,('Mutant accepted',name,p.stdout);results.append({'name':name,'rejected':True,'returncode':p.returncode})
 for name,needle in [('missing-tag','    catherine_qa_bar_tag('),('missing-alpha','    catherine_qa_bar_alpha('),('missing-pack','    catherine_qa_bar_pack('),('missing-submit','    catherine_qa_bar_submit(')]:
  cpp='\n'.join(l for l in base.splitlines()if not l.startswith(needle));assert cpp!=base;compile_case(name,cpp,header,{})
 cpp=base.replace('catherine_qa_bar_creator(bar_entry_lr);','');assert cpp!=base;compile_case('missing-actual-creator-count',cpp,header,{})
 cpp=base.replace('x11,VS32(4),VS32(5)); /* BAR_QA */','x11,VS32(3),VS32(5)); /* BAR_QA */');assert cpp!=base;compile_case('wrong-source-alpha',cpp,header,{})
 compile_case('wrong-textured-LR',base,header.replace('0x70000849d4ull','0x700008488cull'),{})
 for name,needle in [('handle','||LD64(handle)!=LD64(0x7000cc9058ull)+16'),('job','||LD64(job)!=LD64(0x7000cc9fe8ull)+16'),('root','||LD64(root)!=LD64(0x7000cc9058ull)+16')]:
  h=header.replace(needle,'');assert h!=header;compile_case('removed-'+name+'-type-fence',base,h,{'BAR_TINY':name})
 # Original non-observer allocations must survive every materialized callback.
 old=(D/'083fb0.original.c').read_text();new=(D/'083fb0.candidate.c').read_text();calls=lambda s:re.findall(r'(?:f_7000[0-9a-f]+|catherine_[A-Za-z0-9_]+)\(',s)
 for name in ['catherine_native_stage_alpha_alloc','catherine_native_load_icon_alloc','catherine_qa_load_icon_alloc']:
  bad='\n'.join(l for l in new.splitlines()if name+'(' not in l);assert bad!=new
  assert calls(old)!=[x for x in calls(bad)if not x.startswith('catherine_qa_bar_')];results.append({'name':'removed-original-'+name,'rejected':True,'check':'exact original-call subsequence'})
 (D/'negative-controls.json').write_text(json.dumps({'passed':True,'controls':results},indent=2));print(len(results),'negative controls PASS')
