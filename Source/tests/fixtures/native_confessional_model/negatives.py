from pathlib import Path
import subprocess,json,argparse,os
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,required=True);ap.add_argument('--output-root',type=Path,required=True);a=ap.parse_args();R=a.root.resolve();O=a.output_root.resolve();F=O/'actual-source';M=json.loads((R/'Source/build-manifest.json').read_text());cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');base=(O/'native_confessional_model_a.h').read_text();storage=(O/'storage.c').read_text();flags=['-O2','-ffp-contract=off','-fno-strict-aliasing','-march=x86-64-v3','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include')]
def run(cmd):return subprocess.run(list(map(str,cmd)),cwd=O,capture_output=True,text=True)
p=run([cxx,*flags,'-I'+str(O),'-I'+str(F),'-std=c++20','-c',O/'fixture.cpp','-o',O/'fixture.obj']);assert p.returncode==0,p.stderr[-1800:]
changes={
 'native-policy':('||!catherine_native_presentation_enabled()',''),
 'high30-fallback':('!catherine_high_refresh_active()||',''),
 'alpha-field':('ST32(vertex[k]+0x34,alpha)','ST32(vertex[k]+0x30,alpha)'),
 'palette-write':('_mm_setcsr(host);for(unsigned k=0;k<4;++k)ST32','ST32(cf_model.palette+4*cf_model.index,color);_mm_setcsr(host);for(unsigned k=0;k<4;++k)ST32'),
 'first-origin':('s->phase=(double)cf_model_float(s->post);','s->phase=(double)cf_model_float(s->post)+.1;'),
 'rate-note-moves-phase':('s->rate=rate;s->post=post;','s->phase+=.01;s->rate=rate;s->post=post;'),
 'host-csr':('_mm_setcsr(host);','(void)host;'),
 'C-fence':('if(LD64(c)!=LD64(0x7000cca310ull)+16)return 0;',''),
 'P-fence':('if(LD64(p)!=LD64(0x7000cca308ull)+16)return 0;',''),
 'exact2pi':('if(s->phase>6.283185482025146484375)','if(s->phase>=6.283185482025146484375)'),
 'clock-gap':('if(!cf_model.frame||(clock>>32)!=(cf_model.frame>>32)+1)cf_model_disarm();','if(0)cf_model_disarm();'),
 'source-alpha-fence':('for(unsigned k=0;k<4;++k)if(LD32(vertex[k]+0x34)!=expected){_mm_setcsr(host);return;}',''),
 'missing-guest-sine':('f_70005c8010(&c);','c.v[0]=0;'),
 'wrong-current-rate':('s->rate=rate;s->post=post;','s->rate=0x3d4ccccdu;s->post=post;'),
 'retire-generation':('if(cf_model.p==p){uint64_t g=', 'if(0){uint64_t g='),
 'App-fence':('if(!app||!app_vt||LD64(app)!=app_vt+0x10){cf_model_disarm();return;}','if(0){cf_model_disarm();return;}'),
 'unknown-phase16':('(LD32(p+8)==15||LD32(p+8)==17)','(LD32(p+8)==15||LD32(p+8)==16||LD32(p+8)==17)'),
 'phase15-alpha':('cf_model.owner_phase!=17||',''),
 'RNG-state-write':('const uint32_t alpha=(uint32_t)c.v[0];','const uint32_t alpha=(uint32_t)c.v[0];uint64_t random=LD64(0x7000cced98ull);ST32(random+0x1f20,0u);'),
}
rows=[]
for name,(old,new)in changes.items():
 assert old in base,name;candidate=base.replace(old,new)
 if name=='phase15-alpha':candidate=candidate.replace('LD32(cf_model.p+8)!=17||','')
 D=O/'negative-controls'/name;D.mkdir(parents=True,exist_ok=True);(D/'native_confessional_model_a.h').write_text(candidate);(D/'storage.c').write_text(storage)
 p=run([cc,*flags,'-I'+str(D),'-I'+str(F),'-std=c11','-c',D/'storage.c','-o',D/'storage.obj']);(D/'compile.log').write_text(p.stdout+p.stderr);assert p.returncode==0,(name,p.stderr[-1600:])
 p=run([cxx,O/'fixture.obj',D/'storage.obj',O/'publisher.obj','-o',D/'fixture.exe']);(D/'link.log').write_text(p.stdout+p.stderr);assert p.returncode==0,(name,p.stderr[-1600:])
 p=run([D/'fixture.exe']);(D/'run.log').write_text(p.stdout+p.stderr);assert p.returncode!=0,(name,'mutant escaped');rows.append({'name':name,'compiled':True,'returncode':p.returncode,'last_diagnostic':p.stderr.splitlines()[-1]if p.stderr else p.stdout[-200:]})
(O/'negative-result.json').write_text(json.dumps({'passed':True,'controls':rows},indent=2));print(json.dumps({'passed':True,'compiled_negative_controls':len(rows)}))
