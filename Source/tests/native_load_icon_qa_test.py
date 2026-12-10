from native_bar_alternate_test_support import compile_bridge,legacy_path,copy_bridge
from native_bar_test_support import native_bar_expected,native_bar_input
from bar_test_support import materialize_bar,copy_bar_header
from native_icon_test_support import materialize_native_icon,alpha_reference_bridge
"""Actual current producer/creator/pack/submission no-op QA A/B fixture.

External allocator/resource/reference and sine-dispatch dependencies are stable
instrumented doubles; no guest-sine parity or full lifecycle acceptance claimed.
"""
from pathlib import Path
import json,subprocess,os,hashlib,struct
import argparse,sys,re
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2]);ap.add_argument('--output-root',type=Path);ap.add_argument('--preview',type=Path);ap.add_argument('--native-icon-header',type=Path);ap.add_argument('--native-icon-decision-qa-header',type=Path);args=ap.parse_args()
R=args.root.resolve();os.environ['LOAD_ICON_TEST_ROOT']=str(R);F=Path(__file__).parent/'fixtures';P=(args.output_root or R/'Build/native-load-icon-qa-test').resolve();P.mkdir(parents=True,exist_ok=True);D=P/'fixture';D.mkdir(exist_ok=True);copy_bar_header(D)
ICON_HEADER=(args.native_icon_header or R/'Source/native-motion/native_load_icon.h').resolve();os.environ['ICON_PREVIEW_HEADER']=str(args.native_icon_header or '')
M=json.loads((R/'Source/build-manifest.json').read_text());META=json.loads((F/'native_load_icon_qa_callbacks.json').read_text())
from native_load_icon_qa_support import strip_load_icon,add_load_icon,candidate
def local(s):
 s=str(s).replace('\\','/');return R/'Source'/s.split('/Source/',1)[1]if'/Source/'in s else R/s
def effective(u):
 aliases={}
 def visit(n):
  if n.get('external-contents'):aliases[n['name'].replace('\\','/').lower()]=n['external-contents']
  for c in n.get('contents',[]):visit(c)
 for i,s in enumerate(u['command']):
  if s=='-ivfsoverlay':
   for n in json.loads(local(u['command'][i+1]).read_text())['roots']:visit(n)
 s=u['source'];seen=set()
 while s.replace('\\','/').lower()in aliases:
  k=s.replace('\\','/').lower();assert k not in seen;seen.add(k);s=aliases[k]
 return native_bar_input(local(s))
def function(text,n):
 start=text.index('void f_7000'+n+'(Cpu *c) {');end=text.find('\nvoid ',start+30);return text[start:len(text)if end<0 else end].strip()
texts={i:effective(next(u for u in M['units']if u['id']==i)).read_text()for i in set(META['locations'].values())};frozen=(F/'native_load_icon_qa_original.c').read_text();current={}
# Compatibility consumers also inspect callbacks outside this observer's catalog.
unrelated=function(texts[6],'06c460')
assert strip_load_icon(unrelated)==unrelated
try:strip_load_icon(unrelated+'\n catherine_qa_load_icon_unknown();\n')
except AssertionError:pass
else:raise AssertionError('Unknown observer in unrelated callback accepted')
for n,i in META['locations'].items():
 actual=native_bar_expected(materialize_bar(materialize_native_icon(function(texts[i],n))));old=function(frozen,n);assert hashlib.sha256(old.encode()).hexdigest()==META['original'][n]
 actual=candidate(actual,n,bool(args.preview))
 current[n]=actual
 (P/('f_7000'+n+'.candidate.c')).write_text(actual)
DECISION_QA_HEADER=args.native_icon_decision_qa_header or R/'Source/native-motion/qa_native_load_icon.h';
header=args.preview or R/'Source/native-motion/qa_load_icon.h';(P/'qa_load_icon.candidate.h').write_bytes(header.read_bytes())
for src,dst in [('native_load_icon_qa_wire.py','check_wire.py'),('native_load_icon_qa_negatives.py','negatives.py'),('native_load_icon_qa_extra.py','extra_checks.py'),('native_load_icon_qa_reader.py','wire376.py'),('native_load_icon_qa_reader_checks.py','reader_checks.py')]:(P/dst).write_bytes((F/src).read_bytes())

prefix=(F/'native_stage_alpha_qa_harness.cpp').read_text().split('static unsigned cases,')[0]
extra='''alignas(16) static unsigned char load_payload[0x30],load_job[0x168],load_ref[16],load_texture[16];static uint64_t load_vt[4],load_backend=0x70054f6928ull;
'''
prefix=prefix.replace('extern "C" unsigned char* alpha_memory',extra+'extern "C" unsigned char* alpha_memory',1).replace('{++accesses;','{++accesses;if(p==0x7000cc8098ull)return(unsigned char*)&load_backend;',1)
prefix=prefix.replace('void rt_dispatch(Cpu*c){note(c,1);','void rt_dispatch(Cpu*c){note(c,1);if(c->pc==load_backend){float f;memcpy(&f,&c->v[0],4);f=f*.01f;memcpy(&c->v[0],&f,4);return;}')
prefix=prefix.replace('/* ACTUAL_CALLBACKS */','''#include "qa_load_icon.candidate.h"
#include "qa_native_load_icon.h"
void f_700009eeb0(Cpu*c){note(c,30);c->x[0]=(uintptr_t)load_payload;}
void f_700009dad0(Cpu*c){note(c,31);}
void f_70002f0240(Cpu*c){note(c,32);c->x[0]=(uintptr_t)load_texture;}
void f_7000305b30(Cpu*c){note(c,33);c->x[0]=64;}
void f_7000305b40(Cpu*c){note(c,34);c->x[0]=64;}

/* ACTUAL_CALLBACKS */''')
# Expand real textured Source vertices and submitted bytes. UV fields are +0x40/+0x44.
prefix=prefix.replace('vertices[4][0x40]','vertices[4][0x50]').replace('submitted[64]','submitted[288]')
prefix=prefix.replace('unsigned char legacy;', 'unsigned char legacy;uint64_t batch_pool[192],texture_cache[256],batch_cache[256];uint32_t pool_age,pool_index;unsigned char batch_flag;unsigned char extra_quads[2][0x40],extra_lists[2][0x40],extra_links[2][4][0x40],extra_vertices[2][4][0x50];')
prefix=prefix.replace('void f_700007b270(Cpu*c){note(c,8);c->x[0]=(uintptr_t)m.batch;}', 'void f_700007b390(Cpu*c){note(c,8);assert(c->x[0]==(uintptr_t)m.batch); }\nvoid f_700009ce70(Cpu*){abort();}void f_7000083d40(Cpu*){abort();}void f_700029ad90(Cpu*){abort();}\nvoid f_700009c820(Cpu*c){note(c,37);c->x[0]=0;}void f_700007d0e0(Cpu*c){note(c,38);}')
prefix=prefix.replace('void f_70002de4c0(Cpu*){abort();}void f_70002de360(Cpu*){abort();}', '')
prefix=prefix.replace('LD64(desc+0x18)==16&&LD64(desc+0x20)==64&&LD32(desc+0x48)==6', 'LD64(desc+0x18)==24&&LD64(desc+0x20)==(getenv("LOAD_ICON_BATCH_POSITION")?288:96)&&LD32(desc+0x48)==(getenv("LOAD_ICON_BATCH_POSITION")?18:6)')
prefix=prefix.replace(')),64);memcpy(m.indices', ')),LD64(desc+0x20));memcpy(m.indices')
def fn(n,k='original'):return function(frozen,n)if k=='original'else current[n]
common='\n'.join(fn(n)for n in['07b270','0844d0','084450','084350','2fa4b0','2de7e0','2de6b0','2de4c0','2de360'])
parts=[]
for suffix,kind in [('old','original'),('new','candidate')]:
 for n,name in [('083fb0','alloc_'+suffix),('07b4b0','alpha_'+suffix),('07b490','texture_'+suffix),('0737d0','update_'+suffix),('084560','pack_'+suffix),('084720','draw_'+suffix)]:
  s=fn(n,kind).replace('void f_7000'+n+'(Cpu *c)','void '+name+'(Cpu *c)',1)
  for a,b in [('f_700007b490(c)','texture_'+suffix+'(c)'),('f_700007b4b0(c)','alpha_'+suffix+'(c)'),('f_7000083fb0(c)','alloc_'+suffix+'(c)'),('f_7000084560(c)','pack_'+suffix+'(c)')]:s=s.replace(a,b)
  parts.append(s)
tramp=current['5c8010']
code=prefix.replace('/* ACTUAL_CALLBACKS */','void f_7000084650(Cpu*){abort();}\n'+tramp+'\n'+common+'\n'+'\n'.join(parts))
tail=r'''
static unsigned cases,cpu_bad,mem_bad,ledger_bad,reads_bad,records_bad;static uint64_t cursor;static FILE*wire;
static void setup(unsigned mode,unsigned age){reset(0,1.f,0);memset(load_payload,0,sizeof load_payload);memset(load_job,0,sizeof load_job);memset(load_ref,0,sizeof load_ref);memset(load_texture,0,sizeof load_texture);load_vt[0]=0x7000003480;
 put(m.cc,0xfe8,(uintptr_t)load_vt-0x10);put(m.cc,0x58,(uint64_t)0x70009f6a58);put(load_ref,0,(uint64_t)0x70009f6a68);put(load_ref,8,(uintptr_t)load_job);put(load_job,0,(uintptr_t)load_vt);put(load_job,0x10,(uintptr_t)load_payload);put(load_job,0x150,(uint64_t)0x70000737d0);put(load_job,0x160,(uint64_t)0x7000073940);put(load_payload,0,(uint64_t)0x70009f53c0);put(load_payload,8,mode);put(load_payload,0x20,(uintptr_t)load_texture);put(load_payload,0x28,age);put(load_texture,8,(uint64_t)0x7777);
 put(m.cc,0xac8,(uintptr_t)&m.batch_flag);put(m.cc,0xc98,(uintptr_t)&m.pool_age);put(m.cc,0xc90,(uintptr_t)&m.pool_index);put(m.cc,0xc80,(uintptr_t)m.batch_pool);put(m.cc,0xca8,(uintptr_t)m.texture_cache);put(m.cc,0xca0,(uintptr_t)m.batch_cache);m.batch_pool[0]=(uintptr_t)m.batch;

 const unsigned cs[][2]={{0xb24,0x40c90fdb},{0x170c,0x42dc0000},{0x1dcc,0x43328000},{0x1414,0x42990000},{0xf74,0x44dc0000},{0xb28,0x44100000}};for(auto&v:cs)put(m.constants,v[0],v[1]);}
static void drain(){assert(!(qa_load_icon_epoch&1)&&!qa_load_icon_faults);const uint64_t end=qa_load_icon_sequence;assert(end-cursor<=4096);for(uint64_t n=cursor+1;n<=end;++n){const auto&r=qa_load_icon_samples[n%4096];assert(r.sequence==n&&r.frame==r.creation_frame&&r.version==2);if(r.kind==2){assert(!memcmp(r.vertices,m.submitted+24*r.first,96));for(unsigned k=0;k<4;++k){assert(!memcmp(r.vertices+24*k+16,m.vertices[k]+0x40,8));}}assert(fwrite(&r,sizeof r,1,wire)==1);}cursor=end;}

static void multi_before_draw(){
 if(const char*g=getenv("LOAD_ICON_GUARD")){
  if(!strcmp(g,"explicit-indices")){const uint16_t v[6]={0,1,2,2,3,0};memcpy(m.indices,v,12);put(m.quad,0x18,(uintptr_t)m.indices);}
  if(!strcmp(g,"wrong-texture"))put(m.batch,0x48,(uintptr_t)load_texture+8);
  if(!strcmp(g,"fifth-link"))put(m.links[3],0x30,(uintptr_t)m.extra_links[0][0]);
  if(!strcmp(g,"duplicate-vertex"))put(m.links[3],0x18,(uintptr_t)m.vertices[2]);
 }
 const char*e=getenv("LOAD_ICON_BATCH_POSITION");if(!e)return;unsigned at=(unsigned)atoi(e);assert(at<3);
 unsigned char*nodes[3];unsigned extra=0;
 for(unsigned i=0;i<3;++i){if(i==at){nodes[i]=m.list;continue;}unsigned j=extra++;auto*q=m.extra_quads[j];nodes[i]=m.extra_lists[j];put(nodes[i],0x18,(uintptr_t)q);put(q,8,(uintptr_t)m.extra_links[j][0]);put(q,0x10,4u);put(q,0x24,6u);
  for(unsigned k=0;k<4;++k){auto*l=m.extra_links[j][k];put(l,0x18,(uintptr_t)m.extra_vertices[j][k]);put(l,0x30,k==3?0ull:(uint64_t)(uintptr_t)m.extra_links[j][k+1]);auto*v=m.extra_vertices[j][k];put(v,0x10,float(11+i+k));put(v,0x14,float(17+i-k));put(v,0x18,.25f);for(unsigned lane=0;lane<4;++lane)put(v,0x28+lane*4,.2f*(lane+1));put(v,0x40,.125f*(k+1));put(v,0x44,.25f*(k+1));}}
 for(unsigned i=0;i<3;++i)put(nodes[i],0x30,i==2?0ull:(uint64_t)(uintptr_t)nodes[i+1]);put(m.batch,0x28,(uintptr_t)nodes[0]);put(m.batch,0x40,12u);put(m.batch,0x44,18u);
}

int main(){if(getenv("LOAD_ICON_CONSTRUCTOR")){setup(2,3);Cpu c=initial(0x7777,0);auto call=[&](uint64_t texture){c.x[0]=1;c.x[1]=texture;ledger.clear();f_700007b270(&c);assert(c.x[0]==(uintptr_t)m.batch);};
 call((uintptr_t)load_texture);assert(m.pool_age==1&&m.texture_cache[1]==(uintptr_t)load_texture&&m.batch_cache[1]==(uintptr_t)m.batch&&LD64((uintptr_t)m.batch+0x48)==(uintptr_t)load_texture);assert(ledger.size()==3);
 call((uintptr_t)load_texture);assert(m.pool_age==1&&ledger.empty());m.batch_pool[1]=(uintptr_t)m.batch;
 call((uintptr_t)load_texture+8);assert(m.pool_age==2&&m.texture_cache[1]==(uintptr_t)load_texture+8&&LD64((uintptr_t)m.batch+0x48)==(uintptr_t)load_texture+8&&ledger.size()==3);puts("constructor-new/cached/texture-miss PASS");return 0;}
if(const char*target=getenv("LOAD_ICON_TINY")){setup(2,3);memset(tiny_world,0,8);memset(tiny_stage,0,8);memset(tiny_task,0,8);high=true;catherine_timing_publish(bits(.016f));Cpu c=initial(0,0);uint64_t handle=(uintptr_t)load_ref,payload=(uintptr_t)load_payload;if(!strcmp(target,"handle"))handle=0x51000000;if(!strcmp(target,"job"))put(load_ref,8,(uint64_t)0x52000000);if(!strcmp(target,"payload")){payload=0x53000000;put(load_job,0x10,payload);}catherine_qa_load_icon_begin(&c,handle,payload,3,2,bits(2));catherine_qa_load_icon_finish(&c);assert(!qa_load_icon_sequence);return 0;}
 wire=fopen("records.bin","wb");assert(wire);for(unsigned repeat=0;repeat<20;++repeat)for(unsigned fps:{30u,60u,120u,240u,1000u})for(unsigned mode:{0u,1u,2u,3u})for(unsigned age:{0u,1u,2u,54u,55u,56u,109u,110u})for(unsigned pipeline:{0u,1u})for(unsigned hold:{0u,1u}){
 setup(mode,age);put(m.batch,0xb0,pipeline?0u:~0u);high=fps>30;catherine_timing_publish(bits(0.f));catherine_timing_publish(bits(hold?.001f:1.f/30));Memory initial_m=m;unsigned char before_payload[0x30],before_job[0x168];memcpy(before_payload,load_payload,0x30);memcpy(before_job,load_job,0x168);
 Cpu a=initial(0x700009e1a0ull,0);a.x[0]=(uintptr_t)load_ref;ledger.clear();unsigned begin=accesses;update_old(&a);if(mode==2){multi_before_draw();draw(&a,false);}unsigned oldreads=accesses-begin;Memory want=m;unsigned char wantpayload[0x30];memcpy(wantpayload,load_payload,0x30);auto calls=ledger;
 m=initial_m;memcpy(load_payload,before_payload,0x30);memcpy(load_job,before_job,0x168);Cpu b=initial(0x700009e1a0ull,0);b.x[0]=(uintptr_t)load_ref;ledger.clear();begin=accesses;update_new(&b);if(mode==2){if(const char*life=getenv("LOAD_ICON_LIFECYCLE")){if(!strcmp(life,"retire"))catherine_qa_load_icon_retire((uintptr_t)load_payload);if(!strcmp(life,"reuse"))catherine_qa_load_icon_alloc((uintptr_t)m.batch,(uintptr_t)m.quad);if(!strcmp(life,"late"))catherine_timing_publish(bits(.001f));}multi_before_draw();draw(&b,true);}unsigned newreads=accesses-begin;
 ++cases;cpu_bad+=memcmp(&a,&b,sizeof a)!=0;mem_bad+=memcmp(&m,&want,sizeof m)!=0||memcmp(load_payload,wantpayload,0x30)!=0||memcmp(load_job,before_job,0x168)!=0;ledger_bad+=ledger!=calls;const char*env=getenv("CATHERINE_QA_LOAD_ICON");if(!env||!strcmp(env,"0"))reads_bad+=oldreads!=newreads;drain();
 }fclose(wire);printf("{\"cases\":%u,\"CPU\":%u,\"guest_memory\":%u,\"ledger\":%u,\"QAoff_added_read_mismatches\":%u,\"records\":%llu}\n",cases,cpu_bad,mem_bad,ledger_bad,reads_bad,(unsigned long long)cursor);return cpu_bad||mem_bad||ledger_bad||reads_bad;}
'''
code+='\n'+tail
storage=(F/'native_stage_alpha_qa_storage.c').read_text()+'\n#define CATHERINE_LOAD_ICON_QA_IMPLEMENTATION 1\n#include "qa_load_icon.candidate.h"\n'
for name in['native_stage_alpha.h','qa_native_stage_alpha.h','qa_stage_alpha.h']:(D/name).write_bytes((R/'Source/native-motion'/name).read_bytes())
(D/'native_load_icon.h').write_bytes(ICON_HEADER.read_bytes());(D/'qa_native_load_icon.h').write_bytes(DECISION_QA_HEADER.read_bytes());(D/'decision.c').write_bytes((F/'native_load_icon_qa_disabled.c').read_bytes());(D/'qa_load_icon.candidate.h').write_bytes((P/'qa_load_icon.candidate.h').read_bytes());(D/'fixture.cpp').write_text(compile_bridge(code));(D/'storage.c').write_text(storage)
cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');flags=['-O2','-ffp-contract=off','-march=x86-64-v3','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(D)]
def run(cmd,log,env=None):
 p=subprocess.run(cmd,cwd=D,env=env,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT);(D/log).write_text(p.stdout);assert p.returncode==0,(log,p.stdout[-3500:]);return p
pub=effective(next(u for u in M['units']if str(u['source']).replace('\\','/').endswith('/timing-ticks.c')))
run([cc,*flags,'-std=c11','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-c',str(pub),'-o',str(D/'publisher.obj')],'publisher.log')
run([cc,*flags,'-std=c11','-c',str(D/'storage.c'),'-o',str(D/'storage.obj')],'storage.log')
run([cc,*flags,'-std=c11','-c',str(D/'decision.c'),'-o',str(D/'decision.obj')],'decision.log')
run([cxx,*flags,'-fms-extensions','-Wno-microsoft-goto','-std=c++20',str(D/'fixture.cpp'),str(D/'storage.obj'),str(D/'decision.obj'),str(D/'publisher.obj'),'-o',str(D/'fixture.exe')],'compile.log')
results=[]
for mode in['default','0','1']:
 env=os.environ.copy();env.update(CATHERINE_QA_STAGE_ALPHA='0',CATHERINE_QA_NATIVE_STAGE_ALPHA='0',CATHERINE_QA_NATIVE_LOAD_ICON='0');env.pop('CATHERINE_QA_LOAD_ICON',None)
 if mode!='default':env['CATHERINE_QA_LOAD_ICON']=mode
 p=run([str(D/'fixture.exe')],'run-'+mode+'.log',env);r=json.loads(p.stdout);(D/('records-'+mode+'.bin')).write_bytes((D/'records.bin').read_bytes());results.append(dict(mode=mode,result=r))
(P/'callback-test-result.json').write_text(json.dumps(dict(passed=True,results=results,scope='Actual producer/creator/pack/indexreferencedCPU submission no-op A/B; external resource/reference and imported sine dispatch are instrumented opaque test doubles, not sine parity/full scheduler proof.'),indent=2));print(json.dumps(results))
life=[]
for option in['retire','reuse','late']:
 env.update(CATHERINE_QA_LOAD_ICON='1',LOAD_ICON_LIFECYCLE=option);p=run([str(D/'fixture.exe')],'life-'+option+'.log',env);r=json.loads(p.stdout);assert r['records']==3200 and all(r[k]==0 for k in['CPU','guest_memory','ledger','QAoff_added_read_mismatches'])
 raw=(D/'records.bin').read_bytes();assert all(struct.unpack_from('<I',raw,i+104)[0]==0 for i in range(0,len(raw),376));life.append(dict(policy=option,result=r,only_producer_records=True))
(P/'lifecycle-result.json').write_text(json.dumps(dict(passed=True,controls=life),indent=2))

for script in ['check_wire.py','reader_checks.py','negatives.py','extra_checks.py','check_wire.py']:
 p=subprocess.run([sys.executable,str(P/script)],capture_output=True,text=True);(P/(script+'.log')).write_text(p.stdout+p.stderr);assert p.returncode==0,p.stderr[-2500:]
(P/'portable-result.json').write_text(json.dumps(dict(passed=True,wire=376,version=2,actual_textured_branch=True,preview=bool(args.preview)),indent=2))
