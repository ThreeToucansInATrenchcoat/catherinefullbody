from pathlib import Path
import subprocess,json,re,hashlib
import argparse,shutil,os
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,required=True);ap.add_argument('--output-root',type=Path,required=True);ap.add_argument('--base',type=Path,required=True);ap.add_argument('--source-base',type=Path,required=True);ap.add_argument('--header',type=Path,required=True);a=ap.parse_args();R=a.root.resolve();O=a.output_root.resolve();E=a.base.resolve();F=O/'actual-source';O.mkdir(parents=True,exist_ok=True);shutil.copytree(a.source_base,F,dirs_exist_ok=True)
for name in ('fixture.cpp','storage.c','publisher.obj','native_confessional_model_a.h'):shutil.copyfile(E/name,O/name)
shutil.copyfile(a.header,O/'qa_confessional_post.h');s=(O/'fixture.cpp').read_text()
s=s.replace('static uint64_t conf_tiny_base;', 'static uint64_t conf_tiny_base;static uint64_t conf_tiny_size=0x1000;').replace('p<conf_tiny_base+0x1000','p<conf_tiny_base+conf_tiny_size')
s=s.replace('#include "native_confessional_model_a.h"','#include "native_confessional_model_a.h"\n#include "qa_confessional_post.h"',1)
bare=[]
for name in ['70000d1530','70000d08d0','700007b8c0']:
 a=s.index('void new_'+name+'(Cpu *c) {');z=s.index('\n}',a)+2;v=s[a:z]
 for n in ['70000d1530','70000d08d0','700007b8c0']:v=v.replace('new_'+n,'bare_'+n)
 bare.append(v)
pos=s.index('void new_70000d1530(Cpu *c) {');s=s[:pos]+''.join('void bare_'+n+'(Cpu*);\n'for n in ['70000d1530','70000d08d0','700007b8c0'])+s[pos:]
a=s.index('void new_700007b8c0(Cpu *c) {');z=s.index('\n}',a)+2;v=s[a:z]
v=v.replace('const uint64_t model_caller=c->x[30];','const uint64_t model_caller=c->x[30]; uint64_t post_token=0;')
needle='qa_cf_created(c,c->x[20],c->x[21],cf_caller);';assert v.count(needle)==1;v=v.replace(needle,'post_token=qa_cf_post_begin(c->x[20],c->x[21],model_caller); '+needle)
needle='cf_native_created(c,c->x[21],model_caller);';assert v.count(needle)==1;v=v.replace(needle,needle+' qa_cf_post_complete(c,c->x[20],c->x[21],model_caller,post_token);')
s=s[:a]+v+s[z:];pos=s.index('extern "C" void cf_test_clock_force');s=s[:pos]+'\n'.join(bare)+'\n'+s[pos:]
pos=s.index('int main(int argc,char**argv)');s=s[:pos]+r'''
extern "C" void post_test_counts(uint64_t*);extern "C" void post_test_env_reset(void);extern "C" size_t post_test_save(void*,void*);extern "C" void post_test_load(const void*,const void*);extern "C" void post_test_on(unsigned);
static uint32_t post_guest_alpha(const CatherineConfessionalPostRecord&r){
 unsigned mx=__builtin_ia32_stmxcsr();Cpu q={};q.fpcr=0;rt_fpcr_sync(&q);alignas(16)unsigned char scratch[128];q.sp=(uintptr_t)(scratch+128);double phase;memcpy(&phase,&r.model_phase_bits,8);q.v[0]=bits((float)phase);f_70005c8010(&q);q.v[12]=0x42b40000u;fp_op_s(&q,FOP_MUL,0,0,12);float x;uint32_t b=(uint32_t)q.v[0];memcpy(&x,&b,4);uint32_t color=((uint32_t)toint_s(&q,x,3,0,32,0)+0xa5u)|0xffffff00u;uint32_t alpha=expected_alpha(color,0);__builtin_ia32_ldmxcsr(mx);return alpha;
}
static unsigned post_math,source_math;
static FILE*postwire;static unsigned post_controls;static unsigned pair_count,post_count,source_row_count,positive_count,off_read_checks;static uint64_t post_cursor;
static void drain_post(){
 uint64_t end=qa_confessional_post_sequence;assert(!(qa_confessional_post_epoch&1)&&!qa_confessional_post_faults&&end-post_cursor<=4096);
 for(uint64_t n=post_cursor+1;n<=end;++n){const auto&r=qa_confessional_post_records[n&4095];assert(r.sequence==n&&r.version==1&&r.source.kind==1&&r.source.frame==r.frame>>32&&r.source.guest_dt==(uint32_t)r.frame);assert((r.join_flags&7)==7);assert(r.batch==(uintptr_t)m.batch);for(unsigned k=0;k<4;++k){assert(r.source.vertex[k]==(uintptr_t)m.vertices[k]);positive_count+=r.post_alpha[k]!=r.source.alpha[k];}for(unsigned k=0;k<4;++k){assert(r.source.alpha[k]==expected_alpha(r.source.color,r.source.fpcr));++source_math;}
 if((r.core_flags&47)==47&&r.have==3&&r.armed==1&&!r.fpcr&&r.pure_high&&r.pure_native&&!r.legacy&&r.app_type_ok&&!(r.app_flags&4)){
 uint32_t alpha=post_guest_alpha(r);for(unsigned k=0;k<4;++k){assert(r.post_alpha[k]==alpha);++post_math;}}
 assert(fwrite(&r,sizeof r,1,postwire)==1);++post_count;}post_cursor=end;
}
static void observer_pair(unsigned fp,bool h,float dt,bool enabled,unsigned flags,bool fresh,unsigned postOn){
 high=h;cf_policy=enabled;catherine_timing_publish(bits(dt));if(fresh){cf_native_retire(P());setup(3);}else m.alloc=0;
 ST32(P()+8,(flags&4)?15:(flags&8)?16:17);test_app_holder=(uintptr_t)m.app;put(m.cc,0xf98,(uintptr_t)&test_app_holder);put(m.cc,0xf80,0x70009f5000ull);put(m.app,0,0x70009f5010ull);put(m.cc,0xe60,0x70009f6000ull);put(m.batch,0,0x70009f6010ull);m.legacy=flags&1;m.app[0x11]=(flags&2)?4:0;
 Memory before=m;alignas(16)unsigned char modelBefore[8192],qaBefore[16384],modelAfter[8192],qaAfter[16384],modelGot[8192],qaGot[16384];size_t sizes=post_test_save(modelBefore,qaBefore);
 auto resetSource=[](){qa_confessional_epoch=0;qa_confessional_sequence=0;qa_confessional_faults=0;};resetSource();post_test_on(0);
 Cpu a=initial(0x70000cc5b8ull,fp);a.x[0]=H();rt_fpcr_sync(&a);unsigned mx=__builtin_ia32_stmxcsr();ledger.clear();rng_outputs.clear();guest_writes.clear();native_writes.clear();unsigned reads=accesses;
 qa_cf_scope(P(),C());cf_native_scope(&a,P(),C());bare_70000d1530(&a);qa_cf_end();cf_native_end();
 unsigned wantreads=accesses-reads;Memory want=m;auto calls=ledger;auto rng=rng_outputs;auto writes=guest_writes;auto native=native_writes;post_test_save(modelAfter,qaAfter);unsigned wantmx=__builtin_ia32_stmxcsr();uint64_t sourceEnd=qa_confessional_sequence;std::vector<CatherineConfessionalRecord>source;for(uint64_t n=1;n<=sourceEnd;++n)source.push_back(qa_confessional_records[n&4095]);
 m=before;post_test_load(modelBefore,qaBefore);resetSource();post_test_on(postOn);Cpu b=initial(0x70000cc5b8ull,fp);b.x[0]=H();rt_fpcr_sync(&b);__builtin_ia32_ldmxcsr(mx);ledger.clear();rng_outputs.clear();guest_writes.clear();native_writes.clear();reads=accesses;
 qa_cf_scope(P(),C());cf_native_scope(&b,P(),C());new_70000d1530(&b);qa_cf_end();cf_native_end();
 post_test_save(modelGot,qaGot);assert(!memcmp(&a,&b,sizeof a)&&!memcmp(&want,&m,sizeof m)&&calls==ledger&&rng==rng_outputs&&writes==guest_writes&&native==native_writes&&__builtin_ia32_stmxcsr()==wantmx);assert(!memcmp(modelAfter,modelGot,sizes&0xffff)&&!memcmp(qaAfter,qaGot,sizes>>16));assert(qa_confessional_sequence==sourceEnd);for(uint64_t n=1;n<=sourceEnd;++n)assert(!memcmp(&source[n-1],&qa_confessional_records[n&4095],sizeof(CatherineConfessionalRecord)));
 if(!postOn){uint64_t counts[2];post_test_counts(counts);assert(!counts[0]&&!counts[1]&&accesses-reads==wantreads);++off_read_checks;}source_row_count+=(unsigned)sourceEnd;++pair_count;drain_post();
}

static void binding_controls(){
 observer_pair(0,true,1.f/60,true,0,true,1);observer_pair(0,true,1.f/60,true,0,false,1);
 CatherineConfessionalRecord original=qa_confessional_records[qa_confessional_sequence&4095];assert(original.kind==1);Memory base=m;
 for(unsigned kind=0;kind<22;++kind){
  m=base;qa_cf_scope(P(),C());qa_confessional_sequence=0;qa_confessional_epoch=0;qa_confessional_faults=0;post_test_on(1);
  uint64_t token=qa_cf_post_begin((uintptr_t)m.batch,(uintptr_t)m.quad,0x70000d14a4ull);assert(token);CatherineConfessionalRecord row=original;row.sequence=1;qa_confessional_records[1]=row;qa_confessional_sequence=1;qa_confessional_epoch=2;
  Cpu c=initial(0x70000d14a4ull,0);uint64_t b=(uintptr_t)m.batch,q=(uintptr_t)m.quad,caller=0x70000d14a4ull;bool emit=kind==0||kind==18||kind==19||kind==20;
  if(kind==1)qa_confessional_sequence=0;
  if(kind==2)qa_confessional_sequence=2;
  if(kind==3)++token;
  if(kind==4)++qa_confessional_records[1].frame;
  if(kind==5)qa_confessional_faults=1;
  if(kind==6)qa_confessional_epoch=3;
  if(kind==7)b+=8;
  if(kind==8)q+=8;
  if(kind==9)caller=0x1234;
  if(kind==10){ST64(C(),0);conf_tiny_base=C();}
  if(kind==11){ST64(P(),0);conf_tiny_base=P();}
  if(kind==12)qa_confessional_records[1].resource^=8;
  if(kind==13)qa_confessional_records[1].palette+=4;
  if(kind==14)qa_confessional_records[1].vertex[2]=qa_confessional_records[1].vertex[3];
  if(kind==15)ST32((uintptr_t)m.quad+0x10,3);
  if(kind==16)++qa_confessional_records[1].generation;
  if(kind==17)++qa_confessional_records[1].serial;
  if(kind==18){ST64((uintptr_t)m.app,0);conf_tiny_base=(uintptr_t)m.app;conf_tiny_size=sizeof m.app;}
  if(kind==19){ST64((uintptr_t)m.batch,0);conf_tiny_base=(uintptr_t)m.batch;conf_tiny_size=sizeof m.batch;}
  if(kind==20)ST32((uintptr_t)m.batch+0x50,0x3fc00000u);
  if(kind==21)ST32(P()+8,16);
  unsigned deep=conf_tiny_reads;uint64_t before=qa_confessional_post_sequence;Memory want=m;Cpu copy=c;unsigned mx=__builtin_ia32_stmxcsr();qa_cf_post_complete(&c,b,q,caller,token);assert(conf_tiny_reads==deep);conf_tiny_base=0;conf_tiny_size=0x1000;
  assert(!memcmp(&copy,&c,sizeof c)&&!memcmp(&want,&m,sizeof m)&&__builtin_ia32_stmxcsr()==mx);assert(qa_confessional_post_sequence==before+(emit?1:0));
  if(emit){const auto&r=qa_confessional_post_records[(before+1)&4095];if(kind==18)assert(!r.app_type_ok&&r.app_flags==UINT32_MAX);if(kind==19||kind==20)assert(!r.batch_factor_valid);unsigned reads=accesses;qa_cf_post_complete(&c,b,q,caller,token);assert(qa_confessional_post_sequence==before+1&&accesses==reads);}
  drain_post();++post_controls;
 }
 m=base;qa_confessional_faults=0;qa_confessional_epoch=0;cf_native_end();
}
static void strict_flag(const char*text){fixture_setenv("CATHERINE_QA_CONFESSIONAL_POST",text);post_test_env_reset();unsigned before=accesses;uint64_t token=qa_cf_post_begin(0x1111,0x2222,0x70000d14a4ull);if(strcmp(text,"1")){uint64_t counts[2];post_test_counts(counts);assert(!token&&accesses==before&&!counts[0]&&!counts[1]);}else assert(token);printf("{\"strict_flag_passed\":true}\n");}
int main(int argc,char**argv){fixture_setenv("CATHERINE_QA_CONFESSIONAL",argc>1?argv[1]:"1");fixture_setenv("CATHERINE_QA_BAR_MSGWINDOW","0");if(argc>2){strict_flag(argv[2]);return 0;}postwire=fopen("post-records.bin","wb");assert(postwire);
 for(unsigned post:{0u,1u})for(bool policy:{false,true})for(unsigned fp:{0u,0x400000u,0x1000000u,0x2000000u})for(unsigned fps:{30u,60u,120u,240u,1000u})for(unsigned frame=0;frame<90;++frame)observer_pair(fp,fps!=30,1.f/fps,policy,0,frame==0,post);
 for(unsigned flags:{1u,2u,4u,8u})for(unsigned frame=0;frame<30;++frame)observer_pair(0,true,frame%5==0?0.f:frame%3==0?.0006f:.0014f,true,flags,frame==0,1);
 if(argc<=1||!strcmp(argv[1],"1"))binding_controls();fclose(postwire);fprintf(stderr,"postcontrols%u source_math%u model_math%u\n",post_controls,source_math,post_math);printf("{\"passed\":true,\"pairs\":%u,\"off_exact_read_checks\":%u,\"source_records_exact\":%u,\"post_records\":%u,\"changed_post_alpha_fields\":%u}\n",pair_count,off_read_checks,source_row_count,post_count,positive_count);return 0;}
'''
a=s.index('void new_700007b8c0(Cpu *c) {');z=s.index('\n}',a)+2
assert hashlib.sha256(s[a:z].replace('new_700007b8c0','f_700007b8c0').encode()).hexdigest()=='f3a7219ca0f93f43aa602c554457e20842569386ce3aeed4fbb7b5263cb2f7a7', 'Unreviewed actual postcallback body'
(O/'post-fixture.cpp').write_text(s)
st=(O/'storage.c').read_text()
if(O/'base-storage.c').exists():st=(O/'base-storage.c').read_text()
else:(O/'base-storage.c').write_text(st)
st+=r'''

static uint64_t post_clock_queries,post_policy_queries;
static uint64_t post_observed_clock(void){++post_clock_queries;return cf_test_clock_get();}
static int post_observed_high(void){++post_policy_queries;return harness_high();}
static int post_observed_native(void){++post_policy_queries;return cf_policy_getter();}
#undef catherine_announcement_frame_clock
#undef catherine_high_refresh_active
#undef catherine_native_presentation_enabled
#define catherine_announcement_frame_clock post_observed_clock
#define catherine_high_refresh_active post_observed_high
#define catherine_native_presentation_enabled post_observed_native
#define CATHERINE_CONFESSIONAL_POST_QA_IMPLEMENTATION 1
#include "qa_confessional_post.h"
size_t post_test_save(void*m,void*q){_Static_assert(sizeof cf_model<8192&&sizeof qa_cf<16384,"snapshot bounds");memcpy(m,&cf_model,sizeof cf_model);memcpy(q,&qa_cf,sizeof qa_cf);return sizeof cf_model|((size_t)sizeof qa_cf<<16);}
void post_test_load(const void*m,const void*q){memcpy(&cf_model,m,sizeof cf_model);memcpy(&qa_cf,q,sizeof qa_cf);}
void post_test_on(unsigned on){qa_cf_post_cached=on;qa_cf_post_stage.active=0;post_clock_queries=post_policy_queries=0;}
void post_test_counts(uint64_t*x){x[0]=post_clock_queries;x[1]=post_policy_queries;}
void post_test_env_reset(void){qa_cf_post_cached=-1;qa_cf_post_stage.active=0;post_clock_queries=post_policy_queries=0;}
'''
(O/'post-storage.c').write_text(st)
M=json.loads((R/'Source/build-manifest.json').read_text());cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');flags=['-O2','-ffp-contract=off','-fno-strict-aliasing','-march=x86-64-v3','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(O),'-I'+str(F)]
cmds=[[cc,*flags,'-std=c11','-c',str(O/'post-storage.c'),'-o',str(O/'post-storage.obj')],[cxx,*flags,'-std=c++20',str(O/'post-fixture.cpp'),str(O/'post-storage.obj'),str(O/'publisher.obj'),'-o',str(O/'post-fixture.exe')]]
for i,cmd in enumerate(cmds):
 p=subprocess.run(cmd,capture_output=True,text=True);(O/f'compile-{i}.log').write_text(p.stdout+p.stderr);assert p.returncode==0,p.stderr[-2500:]
for mode in ['0','1']:
 p=subprocess.run([str(O/'post-fixture.exe'),mode],cwd=O,capture_output=True,text=True);(O/f'run-{mode}.log').write_text(p.stdout+p.stderr);assert p.returncode==0,p.stderr[-2500:];(O/f'result-{mode}.json').write_text(p.stdout);print(p.stdout)
 if mode=='1':assert json.loads(p.stdout)['post_records']>4096
(O/'core-sha256.txt').write_text(hashlib.sha256((O/'native_confessional_model_a.h').read_bytes()).hexdigest())
