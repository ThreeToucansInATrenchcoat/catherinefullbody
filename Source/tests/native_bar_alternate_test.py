from pathlib import Path
import importlib.util,json,hashlib,shutil,re,subprocess,os,argparse,sys
A=argparse.ArgumentParser();A.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2]);A.add_argument('--output-root',type=Path);A.add_argument('--header',type=Path);A.add_argument('--disabled',action='store_true');a=A.parse_args();R=a.root.resolve();P=(a.output_root or R/'Build/native-bar-alternate-test').resolve();P.mkdir(parents=True,exist_ok=True);F=P/'fixture';F.mkdir(exist_ok=True);INPUT=Path(__file__).parent/'fixtures/native_bar_alternate';FX=INPUT/'fixture-inputs';HEADER=a.header or INPUT/'native_bar_alt.candidate.h'
if a.header is None:assert HEADER.read_bytes()==(R/'Source/native-motion/native_bar_alt.h').read_bytes(),'Production/fixture alternate header mismatch'
s=importlib.util.spec_from_file_location('extract',R/'Source/tests/fixtures/native_rotation_extract.py');e=importlib.util.module_from_spec(s);s.loader.exec_module(e);cat=e.catalog()
def fn(n):
 p,t=cat['7000'+n];a=t.index('void f_7000'+n+'(Cpu *c) {');b=t.find('\nvoid ',a+8);return t[a:b if b>=0 else len(t)].strip()
names=['06c670','06c460','06c810','07b490','07b4b0','07c070','083fb0','084650','084560','084720']
common=['07b270','084490','084350','084450','0844d0','2fa4b0','2de7e0','2de6b0','2de4c0','2de360','5c8010']
reference=(INPUT/'reference.c').read_text();actual={n:fn(n)for n in names};old={n:re.search(r'void f_7000'+n+r'\(Cpu \*c\) \{.*?(?=\nvoid |\Z)',reference,re.S)[0].strip()for n in names};new=dict(old)
new['06c670']=new['06c670'].replace('    FN_ENTER(0x700006c670ull);','    FN_ENTER(0x700006c670ull);\n    catherine_native_bar_alt_begin(c,c->x[0]);')
new['06c670']=new['06c670'].replace('const unsigned backdrop_tick =','const unsigned alt_fallback_step =').replace('(LD8(0x7000d06360ull) & 1u) || catherine_timing_tick();','(LD8(0x7000d06360ull) & 1u) || catherine_timing_tick();\n    const unsigned backdrop_tick=catherine_native_bar_alt_step(alt_fallback_step);')
for base in ['x9','x10']:
 target='{ uint64_t ea = '+base+' + 0x14ull; ST32(ea, (uint32_t)x8); }';assert new['06c670'].count(target)==2
 new['06c670']=new['06c670'].replace(target,target+'\n    catherine_native_bar_alt_scalar((uint32_t)x8,backdrop_tick);')
new['06c670']=new['06c670'].replace('c->sp = sp_; return;','c->sp = sp_; catherine_native_bar_alt_end(); return;')
new['06c810']=new['06c810'].replace('    FN_ENTER(0x700006c810ull);','    FN_ENTER(0x700006c810ull);\n    catherine_native_bar_alt_retire();')
new['07b490']=new['07b490'].replace('    FN_ENTER(0x700007b490ull);','    FN_ENTER(0x700007b490ull);\n    catherine_native_bar_alt_creator(c->x[30]);')
new['07b4b0']=new['07b4b0'].replace('    FN_ENTER(0x700007b4b0ull);','    FN_ENTER(0x700007b4b0ull);\n    const uint64_t alt_caller=c->x[30];const uint32_t alt_word=(uint32_t)c->x[0];')
target='    catherine_native_load_icon_tag(c->x[20],c->x[21],native_load_icon_caller);';assert new['07b4b0'].count(target)==1
new['07b4b0']=new['07b4b0'].replace(target,target+'\n    {const uint32_t w[4]={alt_word,alt_word,alt_word,alt_word};catherine_native_bar_alt_tag(c->x[20],c->x[21],alt_caller,w);}')
target='    catherine_native_bar_alloc(x19,x20); /* NATIVE_BAR */';assert new['083fb0'].count(target)==1
new['083fb0']=new['083fb0'].replace(target,target+'\n    catherine_native_bar_alt_alloc(x19,x20);')
target='catherine_native_load_icon_bits_qa(c,c->x[0],c->x[2],(uint32_t)c->x[8]-1,x12,VS32(4),native_icon_opacity,(uint32_t)x10,0)';assert new['084560'].count(target)==1
new['084560']=new['084560'].replace(target,'catherine_native_bar_alt_bits(c,c->x[0],c->x[2],(uint32_t)c->x[8]-1,x12,VS32(4),native_icon_opacity,'+target+')')
pins={n:hashlib.sha256(fn(n).encode()).hexdigest()for n in names+common};expected=json.loads((INPUT/'expected-source-pins.json').read_text())
for n in common:assert pins[n]==expected[n],('Unreviewed common Source',n)
prior_revision=dict(new)
# Build-only revision of current installed callback; exactSource loaded boolean retains load/order.
v=new['06c670']
v=v.replace('    const unsigned alt_fallback_step = !lounge_slot || !LD64(lounge_slot) ||','    const unsigned alt_no_lounge = !lounge_slot || !LD64(lounge_slot);\n    const unsigned alt_fallback_step = alt_no_lounge ||')
v=v.replace('catherine_native_bar_alt_scalar((uint32_t)x8,backdrop_tick);','catherine_native_bar_alt_scalar((uint32_t)x8,backdrop_tick,alt_no_lounge);')
assert v.count('alt_no_lounge')==6
new['06c670']=v

for n in names:
 assert hashlib.sha256(old[n].encode()).hexdigest()==expected[n],('Frozen reference drift',n)
 assert actual[n]in(old[n],prior_revision[n],new[n]),('Unknown actual Source delta',n)
 if actual[n]==new[n]:new[n]=actual[n] # Installed candidate is compiled byte-exact; never inject twice.
(P/'source-pins.json').write_text(json.dumps(pins,indent=2))
for n in names:(P/(n+'.original.c')).write_text(old[n]);(P/(n+'.candidate.c')).write_text(new[n])
# Every old line/call remains: insertions only except a bounded wrapper of the existing bits expression.
for n in names:
 calls=lambda x:re.findall(r'(?:f_7000[0-9a-f]+|catherine_[A-Za-z0-9_]+)\(',x)
 assert calls(old[n])==[x for x in calls(new[n]) if not x.startswith('catherine_native_bar_alt_')],n
 assert old[n].count('musttail')==new[n].count('musttail'),n
prefix=(FX/'prefix.cpp').read_text().replace('assert(LD64(desc+0x18)==16','assert((LD64(desc+0x18)==24||LD64(desc+0x18)==16)')
prefix=prefix.replace('}m;','unsigned char rootjob[0x168],rootdata[0x20],rootref[16],movieglobals[8];}m;').replace('if(p>=0x7000d00000ull','if(p>=0x7000d02608ull&&p<0x7000d02618ull)return m.rootref+p-0x7000d02608ull;if(p>=0x7000d0637cull&&p<0x7000d06384ull)return m.movieglobals+p-0x7000d0637cull;if(p>=0x7000d00000ull')
prefix+='\nstatic bool authored_main_reference=false;extern "C" unsigned harness_alt_movie_seen(void);\n'
prefix+='extern "C" void harness_set_epoch(unsigned);extern "C" unsigned harness_alt_quiet(void);extern "C" unsigned harness_alt_interval_armed(void);extern "C" void harness_alt_identity_edit(unsigned);\n'
prefix+='\n#include "qa_native_load_icon.h"\n#define catherine_high_refresh_active harness_high\n#define catherine_native_presentation_enabled harness_bar_policy\n#include "native_bar_alt.h"\n#undef catherine_high_refresh_active\n#undef catherine_native_presentation_enabled\n'
proto='\n'.join('void bar_'+n+'_'+side+'(Cpu*);'for n in names for side in ['old','new'])+'\n'+'\n'.join('void f_7000'+n+'(Cpu*);'for n in common)
parts=[]
for side,src in [('old',old),('new',new)]:
 for n,v in src.items():
  if side=='old'and n=='06c670':v=v.replace('(LD8(0x7000d06360ull) & 1u) || catherine_timing_tick();','(LD8(0x7000d06360ull) & 1u) || catherine_timing_tick();\n    (void)0;').replace('const unsigned backdrop_tick =','const unsigned base_tick =').replace('    (void)0;','    const unsigned backdrop_tick=authored_main_reference?catherine_timing_tick():base_tick;')
  for m in names:v=v.replace('f_7000'+m,'bar_'+m+'_'+side)
  parts.append(v)
(F/'fixture.cpp').write_text(prefix+'\n'+proto+'\n'+'\n'.join(fn(n)for n in common)+'\n'+'\n'.join(parts)+'\n'+(FX/'reset.cpp').read_text()+'\n'+(FX/'setup.cpp').read_text()+'\n'+(INPUT/'harness.cpp').read_text())
(F/'storage.c').write_text((FX/'storage.c').read_text()+'\n#define CATHERINE_NATIVE_LOAD_ICON_QA_IMPLEMENTATION 1\n#include "qa_native_load_icon.h"\n#define CATHERINE_NATIVE_BAR_ALT_IMPLEMENTATION 1\n#include "native_bar_alt.h"\nunsigned harness_alt_movie_seen(void){return catherine_native_bar_alt.movie_seen;}\n')
with (F/'storage.c').open('a')as f:f.write('\nunsigned harness_alt_interval_armed(void){return catherine_native_bar_alt.interval.armed;}\nvoid harness_alt_identity_edit(unsigned k){switch(k){case0:break;}}\n'.replace('switch(k){case0:break;}','switch(k){case 0:catherine_native_bar_alt.movie_job+=8;break;case 1:catherine_native_bar_alt.movie_rootjob+=8;break;case 2:catherine_native_bar_alt.movie_rootdata+=8;break;case 3:catherine_native_bar_alt.movie_texture+=8;break;case 4:catherine_native_bar_alt.movie_id+=1;break;}'))
with (F/'storage.c').open('a')as f:f.write('\nunsigned harness_alt_quiet(void){if(catherine_native_bar_alt.active||catherine_native_bar_alt.begun||catherine_native_bar_alt.count||catherine_native_bar_alt.current.scope||catherine_native_bar_alt.interval.scope)return 0;for(unsigned i=0;i<32;i++)if(catherine_native_bar_alt.tags[i].quad)return 0;return 1;}\n')
for n in ['qa_native_load_icon.h','native_stage_alpha.h','qa_native_stage_alpha.h','qa_stage_alpha.h','qa_load_icon.h','native_load_icon.h','qa_bar_msgwindow.h','native_bar_mode0.h']:shutil.copyfile(R/'Source/native-motion'/n,F/n)
shutil.copyfile(R/'Source/native-motion/qa_load_icon.h',F/'qa_load_icon.candidate.h');shutil.copyfile(HEADER,F/'native_bar_alt.h')
pub=e.effective(next(u for u in e.manifest['units']if str(u['source']).replace('\\','/').endswith('/timing-ticks.c')));(F/'publisher.c').write_text(pub.read_text()+'\nvoid harness_set_epoch(unsigned e){announcement_frame_epoch=e;}\n')
cc=e.manifest['compiler'];flags=['-O2','-ffp-contract=off','-march=x86-64-v3','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(F)]
def run(cmd,label):
 x=subprocess.run(cmd,cwd=F,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT);(P/(label+'.log')).write_text(x.stdout);assert x.returncode==0,(label,x.stdout[-4000:]);return x
run([cc,*flags,'-std=c11','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-c',str(F/'publisher.c'),'-o',str(F/'publisher.obj')],'publisher')
run([cc,*flags,'-std=c11','-c',str(F/'storage.c'),'-o',str(F/'storage.obj')],'storage')
run([cc,*flags,'-std=c++20',str(F/'fixture.cpp'),str(F/'publisher.obj'),str(F/'storage.obj'),'-o',str(F/'fixture.exe')],'compile')

if a.disabled:os.environ['ALT_FORCE_OFF']='1'
x=run([str(F/'fixture.exe')],'run');result=json.loads(x.stdout.splitlines()[-1]);result.update(asset_free=True,Source_writes=False,controlled_only=True,disabled_real_core=a.disabled,header_sha256=hashlib.sha256(HEADER.read_bytes()).hexdigest());(P/'result.json').write_text(json.dumps(result,indent=2));print(x.stdout)
