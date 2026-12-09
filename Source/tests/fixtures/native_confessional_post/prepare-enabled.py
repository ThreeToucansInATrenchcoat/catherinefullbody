from pathlib import Path
import subprocess,json,re,argparse,os,shutil
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,required=True);ap.add_argument('--output-root',type=Path,required=True);ap.add_argument('--base',type=Path,required=True);ap.add_argument('--header',type=Path,required=True);a=ap.parse_args();R=a.root.resolve();O=a.output_root.resolve();F=a.base.resolve();O.mkdir(parents=True,exist_ok=True);shutil.copyfile(a.header,O/'native_confessional_model_a.h');s=(F/'fixture.cpp').read_text()
s=s.replace('struct ReadonlyWindow{uint64_t address;unsigned char bytes[16];}', 'struct ReadonlyWindow{uint64_t address;alignas(16) unsigned char bytes[16];}')
s=s.replace('#include "qa_confessional.h"','#include "qa_confessional.h"\n#include "native_confessional_model_a.h"',1)
pos=s.index('static int catherine_high_refresh_active()');s=s[:pos]+'static bool cf_policy=true;extern "C" int cf_policy_getter(){return cf_policy;}\n'+s[pos:]
s=s.replace('static void note(Cpu*c,unsigned id){','static void note(Cpu*c,unsigned id){if(private_begin&&c->sp>=private_begin&&c->sp<=private_end){++private_calls;return;}')
pos=s.index('extern "C" unsigned char* alpha_memory');s=s[:pos]+'static uint64_t private_begin,private_end;static unsigned private_calls;\n'+s[pos:]
needle='extern "C" unsigned char* alpha_memory(uint64_t p){';assert needle in s
s=s.replace(needle,needle+'if(private_begin&&p>=private_begin-16&&p<private_end+16){if(p<private_begin||p>=private_end){fprintf(stderr,"PRIVATE128 OOB %llx\\n",(unsigned long long)p);abort();}return(unsigned char*)(uintptr_t)p;}')

trace=r"""
using GuestWrite=std::array<uint64_t,4>;static std::vector<GuestWrite>guest_writes,native_writes;
static void source_store(uint64_t p,u128 v,unsigned n){if(!(private_begin&&p>=private_begin&&p+n<=private_end))guest_writes.push_back({p,n,(uint64_t)v,(uint64_t)(v>>64)});memcpy(alpha_memory(p),&v,n);}
extern "C" void cf_test_store32(uint64_t p,uint32_t v){bool okay=false;for(unsigned k=0;k<4;++k)okay|=p==(uintptr_t)m.vertices[k]+0x34;if(!okay){fprintf(stderr,"NATIVE_FIELD %llx\\n",(unsigned long long)p);abort();}native_writes.push_back({p,4,v,0});memcpy(alpha_memory(p),&v,4);}
"""
pos=s.index('#undef LD8');s=s[:pos]+trace+s[pos:]
for size,typ in [(8,'uint8_t'),(16,'uint16_t'),(32,'uint32_t'),(64,'uint64_t'),(128,'u128')]:
 old=f'#define ST{size}(p,v) (*({typ}*)alpha_memory(p)=({typ})(v))';assert old in s,old;s=s.replace(old,f'#define ST{size}(p,v) source_store((uint64_t)(p),(u128)({typ})(v),{size//8})')
a=s.index('void f_70005c8010(Cpu *c) {');z=s.index('\n}',a)+2;v=s[a:z].replace('void f_70005c8010(','static void actual_sine_import(')
s=s[:a]+v+'\nvoid f_70005c8010(Cpu*c){uint64_t oldb=private_begin,olde=private_end;bool priv=c->sp<(uintptr_t)m.stack||c->sp>(uintptr_t)(m.stack+sizeof m.stack);if(priv){private_begin=c->sp-128;private_end=c->sp;}actual_sine_import(c);private_begin=oldb;private_end=olde;}\n'+s[z:]
s=s.replace('qa_cf_retire(c->x[0]-0x38ull);','qa_cf_retire(c->x[0]-0x38ull); cf_native_retire(c->x[0]-0x38ull);')
for name in ['new_70000d1530','new_70000d08d0','new_700007b8c0']:
 a=s.index('void '+name+'(Cpu *c) {');z=s.index('\n}',a)+2;v=s[a:z]
 if name=='new_70000d1530':
  v=v.replace('FN_ENTER(0x70000d1530ull);','FN_ENTER(0x70000d1530ull); uint32_t model_delta=0; cf_native_producer(c->x[0],c->x[30]);')
  point='{ uint64_t ea = x23 + x22; c->v[1] = LD32(ea); }';assert v.count(point)==2;v=v.replace(point,point+' model_delta=(uint32_t)c->v[0];')
  v=re.sub(r'(qa_cf_phase\(([^;]+)\);)',lambda m:m[1]+' cf_native_phase('+m[2].split(',')[0]+','+m[2].split(',')[1]+',model_delta,(uint32_t)c->v[0]);',v)
  v=re.sub(r'(qa_cf_color\(([^;]+)\);)',lambda m:m[1]+' cf_native_color('+m[2].split(',')[0]+','+m[2].split(',')[1]+','+m[2].split(',')[-1]+');',v)
 elif name=='new_70000d08d0':
  v=v.replace('qa_cf_draw(c->x[2],c->x[1]);','qa_cf_draw(c->x[2],c->x[1]); cf_native_draw(c->x[2],c->x[1]);').replace('qa_cf_palette(x9+x8,(uint32_t)c->x[4]);','qa_cf_palette(x9+x8,(uint32_t)c->x[4]); cf_native_palette(x9+x8,(uint32_t)c->x[4]);')
 else:
  v=v.replace('FN_ENTER(0x700007b8c0ull);','FN_ENTER(0x700007b8c0ull); const uint64_t model_caller=c->x[30];')
  v=v.replace('qa_cf_quad(cf_caller,c->x[0]);','qa_cf_quad(cf_caller,c->x[0]); cf_native_quad(model_caller,c->x[0]);').replace('qa_cf_created(c,c->x[20],c->x[21],cf_caller);','qa_cf_created(c,c->x[20],c->x[21],cf_caller); cf_native_created(c,c->x[21],model_caller);')
 s=s[:a]+v+s[z:]
s=s.replace('qa_cf_scope(x19,x19-0x300ull);','qa_cf_scope(x19,x19-0x300ull); cf_native_scope(c,x19,x19-0x300ull);')
s=s.replace('qa_cf_end();','qa_cf_end(); cf_native_end();')
s=s[:s.index('int main(){')]+r'''
extern "C" void cf_test_clock_force(uint64_t);extern "C" double cf_test_phase(unsigned);extern "C" unsigned cf_test_armed(unsigned);extern "C" unsigned cf_test_rate(unsigned);extern "C" unsigned cf_test_first_armed(void);extern "C" unsigned cf_test_have(unsigned);extern "C" uint64_t cf_test_generation(void);extern "C" void cf_test_seed(unsigned,double);
static uint64_t test_app_holder;static unsigned checks,changed,sourcecalls,zero_holds,first_exact,edges;
static void native_pair(unsigned fp,bool h,float dt,bool enabled,unsigned index,bool fresh,unsigned flags=0){
 high=h;cf_policy=enabled;catherine_timing_publish(bits(dt));if(fresh){cf_native_retire(P());setup(index);}else m.alloc=0;ST32(P()+8,(flags&4)?15:(flags&8)?16:(flags&32)?18:(flags&64)?0:17);test_app_holder=(uintptr_t)m.app;put(m.cc,0xf98,(uintptr_t)&test_app_holder);put(m.cc,0xf80,0x70009f5000ull);put(m.app,0,0x70009f5010ull);m.legacy=flags&1;m.app[0x11]=(flags&2)?4:0;
 Memory before=m;Cpu a=initial(0x70000cc5b8ull,fp);a.x[0]=H();rt_fpcr_sync(&a);unsigned mx=__builtin_ia32_stmxcsr();ledger.clear();rng_outputs.clear();guest_writes.clear();native_writes.clear();old_70000d1530(&a);Memory want=m;auto calls=ledger;auto rng=rng_outputs;auto writes=guest_writes;unsigned wantmx=__builtin_ia32_stmxcsr();
 m=before;Cpu b=initial(0x70000cc5b8ull,fp);b.x[0]=H();rt_fpcr_sync(&b);__builtin_ia32_ldmxcsr(mx);ledger.clear();rng_outputs.clear();guest_writes.clear();native_writes.clear();double prevphase[128],afterphase[128];unsigned prevarmed[128];for(unsigned i=0;i<128;++i){prevphase[i]=cf_test_phase(i);prevarmed[i]=cf_test_armed(i);}qa_cf_scope(P(),C());cf_native_scope(&b,P(),C());for(unsigned i=0;i<128;++i)afterphase[i]=cf_test_phase(i);new_70000d1530(&b);qa_cf_end();cf_native_end();
 assert(!memcmp(&a,&b,sizeof a)&&calls==ledger&&rng==rng_outputs&&writes==guest_writes&&__builtin_ia32_stmxcsr()==wantmx);
 const bool fallback=!h||!enabled||fp||flags||bits(dt)>0x3dcccccdu;if(fallback)assert(native_writes.empty());
 for(unsigned i=0;i<128;++i)if(prevarmed[i]&&cf_test_armed(i))assert(cf_test_phase(i)==afterphase[i]);
 for(unsigned i=0;i<128;++i)if(!prevarmed[i]&&cf_test_armed(i))assert(cf_test_phase(i)==(double)*(float*)(m.land+0x30+0x300+0x38+(i<64?0x1c:0x224)+4*(i%64)));
 if((!fallback||(flags==4&&h&&enabled&&!fp))&&rng.size()==128){unsigned saved=__builtin_ia32_stmxcsr();Cpu q={};rt_fpcr_sync(&q);for(unsigned i=0;i<128;++i){q.v[0]=bits(fromint_s(&q,rng[i]%10,32,1,0));q.v[1]=0x42c80000u;q.v[2]=0x3d4ccccdu;fp_op_s(&q,FOP_DIV,0,0,1);fp_op_s(&q,FOP_ADD,0,0,2);assert(cf_test_rate(i)==(uint32_t)q.v[0]);}__builtin_ia32_ldmxcsr(saved);}
 if(flags==4)for(unsigned i=0;i<128;++i)assert(!cf_test_armed(i));
 if(flags&(8|32|64))for(unsigned i=0;i<128;++i)assert(!cf_test_armed(i)&&!cf_test_have(i));
 if(dt==0&&h&&enabled&&!fp&&!flags)for(unsigned i=0;i<128;++i)if(prevarmed[i]&&cf_test_armed(i)){assert(prevphase[i]==cf_test_phase(i));++zero_holds;}
 for(unsigned k=0;k<4;++k){unsigned oldalpha=*(uint32_t*)(want.vertices[k]+0x34),newalpha=LD32((uintptr_t)m.vertices[k]+0x34);if(fallback||fresh){assert(oldalpha==newalpha);if(fresh)++first_exact;}else if(oldalpha!=newalpha)++changed;memcpy(want.vertices[k]+0x34,&newalpha,4);}
 assert(!memcmp(&want,&m,sizeof m));++checks;sourcecalls+=rng.size();drain();
}

static Cpu direct_quad(unsigned slot){
 unsigned bank=slot/64,index=slot%64;uint64_t palette=H()+(bank?0x324:0x11c);Cpu q=initial(0x70000d14a4ull,0);for(unsigned i=0;i<4;++i)q.x[i]=(uintptr_t)m.payloads[bank];q.x[4]=LD32(palette+4*index);q.x[5]=(uintptr_t)m.models[bank];q.x[6]=q.x[7]=0;m.alloc=0;old_700007b8c0(&q);
 cf_native_scope(&q,P(),C());cf_native_producer(H(),0x70000cc5b8ull);cf_native_draw(palette,(uintptr_t)m.models[bank]);/* Palette operand comes from exact Source array in this controlled direct test. */
 cf_native_palette(palette+4*index,LD32(palette+4*index));cf_native_quad(0x70000d14a4ull,(uintptr_t)m.quad);return q;
}

static void warm_first_controls(){
 native_pair(0,true,1.f/60,true,3,true,4);
 for(unsigned i=0;i<4&&!catherine_timing_tick();++i)native_pair(0,true,1.f/60,true,3,false,4);
 assert(catherine_timing_tick());for(unsigned i=0;i<128;++i)assert(!cf_test_armed(i));
 native_pair(0,true,.0006f,true,3,false);assert(!catherine_timing_tick());unsigned slot=cf_test_first_armed();assert(slot<128);++edges;
 native_pair(0,true,.0006f,true,3,false,2);assert(cf_test_first_armed()==128);++edges;
 native_pair(0,true,.0006f,true,3,false);assert(!catherine_timing_tick()&&cf_test_first_armed()==128&&native_writes.empty());++edges;
 for(unsigned i=0;i<4&&cf_test_first_armed()==128;++i)native_pair(0,true,1.f/60,true,3,false);
 assert(cf_test_first_armed()<128);++edges;
 native_pair(0,true,1.f/60,true,3,false,4);assert(cf_test_first_armed()==128&&native_writes.empty());++edges;
}
static void direct_controls(){
 native_pair(0,true,1.f/60,true,3,true);native_pair(0,true,1.f/60,true,3,false);unsigned slot=cf_test_first_armed();assert(slot<128);
 for(unsigned mx:{0x1f80u,0x1f85u,0x3f85u,0x5f85u,0x7f85u,0x9fc0u}){
  Cpu q=direct_quad(slot),before=q;Memory want=m;__builtin_ia32_ldmxcsr(mx);cf_native_created(&q,(uintptr_t)m.quad,0x70000d14a4ull);assert(!memcmp(&q,&before,sizeof q)&&__builtin_ia32_stmxcsr()==mx);
  for(unsigned k=0;k<4;++k)memcpy(want.vertices[k]+0x34,m.vertices[k]+0x34,4);assert(!memcmp(&want,&m,sizeof m));cf_native_end();++edges;
 }
 for(unsigned which=0;which<5;++which){Cpu q=direct_quad(slot);if(which<4){uint32_t x=LD32((uintptr_t)m.vertices[which]+0x34)^1;ST32((uintptr_t)m.vertices[which]+0x34,x);}else put(m.links[3],0x30,(uintptr_t)m.links[0]);Memory want=m;Cpu before=q;unsigned mx=__builtin_ia32_stmxcsr();cf_native_created(&q,(uintptr_t)m.quad,0x70000d14a4ull);assert(!memcmp(&want,&m,sizeof m)&&!memcmp(&before,&q,sizeof q)&&mx==__builtin_ia32_stmxcsr());cf_native_end();if(which==4)put(m.links[3],0x30,0ull);++edges;}
 
 for(uint32_t phasebits:{0u,1u,0x00800000u,0x3fc90fdbu,0x40c90fdau,0x40c90fdbu}){
  cf_test_seed(slot,(double)([] (uint32_t v){float f;memcpy(&f,&v,4);return f;})(phasebits));
  Cpu q=direct_quad(slot),before=q,oracle=initial(0,0);rt_fpcr_sync(&oracle);oracle.v[0]=phasebits;f_70005c8010(&oracle);oracle.v[12]=0x42b40000u;fp_op_s(&oracle,FOP_MUL,0,0,12);uint32_t sinbits=(uint32_t)oracle.v[0];float value;memcpy(&value,&sinbits,4);unsigned color=((uint32_t)toint_s(&oracle,value,3,0,32,0)+0xa5u)|0xffffff00u;unsigned expected=expected_alpha(color,0);
  Memory want=m;unsigned mx=__builtin_ia32_stmxcsr();cf_native_created(&q,(uintptr_t)m.quad,0x70000d14a4ull);assert(!memcmp(&before,&q,sizeof q)&&__builtin_ia32_stmxcsr()==mx);
  for(unsigned k=0;k<4;++k){assert(LD32((uintptr_t)m.vertices[k]+0x34)==expected);memcpy(want.vertices[k]+0x34,m.vertices[k]+0x34,4);}assert(!memcmp(&m,&want,sizeof m));cf_native_end();++edges;
 }
 cf_native_end();unsigned reads=accesses,mx=__builtin_ia32_stmxcsr();for(unsigned i=0;i<10000;++i)cf_native_created((Cpu*)1,0x987654,0x1234);assert(reads==accesses&&mx==__builtin_ia32_stmxcsr());++edges;
 // Same-address actual constructor reset and resource rebind are exercised by
 // unmodified constructor/resource_pairs below. Null resources disarm without ABA.
 auto saved=LD64(H()+8);ST64(H()+8,0);Cpu q=initial(0,0);cf_native_scope(&q,P(),C());assert(!cf_test_armed(slot));ST64(H()+8,saved);cf_native_end();++edges;
}

int main(int argc,char**argv){
#ifdef _WIN32
 wire=fopen("NUL","wb");
#else
 wire=fopen("/dev/null","wb");
#endif
 assert(wire);_putenv_s("CATHERINE_QA_CONFESSIONAL",argc>1?argv[1]:"0");_putenv_s("CATHERINE_QA_BAR_MSGWINDOW","0");
 for(bool policy:{false,true})for(unsigned fp:{0u,0x400000u,0x1000000u,0x2000000u})for(unsigned fps:{30u,60u,120u,240u,1000u}){
  for(unsigned frame=0;frame<240;++frame)native_pair(fp,fps!=30,1.f/fps,policy,3,frame==0);
 }
 
 for(unsigned fps:{60u,120u,240u,1000u}){
  for(unsigned i=0;i<180;++i){float dt=(i>=45&&i<65)?0.f:(i%4==0?.0006f:i%4==1?.0014f:i%4==2?1.f/fps:.016f);native_pair(0,true,dt,true,15,i==0);}
 }
 for(unsigned flags:{1u,2u,4u,8u,32u,64u})for(unsigned i=0;i<30;++i)native_pair(0,true,1.f/60,true,0,i==0,flags);
 for(float dt:{-0.f,-.001f,.11f,1.f}){native_pair(0,true,dt,true,0,true);++edges;}
 for(unsigned i=0;i<2;++i){setup();ST32(P()+8,17);Cpu c=initial(0,0);uint64_t addr=i?P():C(),save=LD64(addr);ST64(addr,0);conf_tiny_base=addr;unsigned before=conf_tiny_reads;cf_native_scope(&c,P(),C());assert(conf_tiny_reads==before);conf_tiny_base=0;ST64(addr,save);++edges;}
 setup();ST32(P()+8,17);Cpu c=initial(0,0);cf_native_scope(&c,P(),C());auto generation=cf_test_generation();cf_native_retire(P());cf_native_scope(&c,P(),C());assert(cf_test_generation()!=generation);++edges;
 
 // Repeated same epoch, then missing/rewound clock: no catchup and explicit disarm.
 native_pair(0,true,1.f/60,true,3,true);native_pair(0,true,1.f/60,true,3,false);
 Cpu q=initial(0,0);auto clock=catherine_announcement_frame_clock();unsigned slot=cf_test_first_armed();assert(slot<128);double phase=cf_test_phase(slot);assert(cf_test_armed(slot));
 for(unsigned i=0;i<3;++i){cf_native_scope(&q,P(),C());cf_native_producer(H(),0x70000cc5b8ull);cf_native_end();assert(cf_test_phase(slot)==phase);}++edges;
 cf_test_clock_force(clock+(3ull<<32));cf_native_scope(&q,P(),C());assert(!cf_test_armed(slot));cf_native_end();cf_test_clock_force(0);++edges;
 native_pair(0,true,1.f/60,true,3,true);native_pair(0,true,1.f/60,true,3,false);clock=catherine_announcement_frame_clock();cf_test_clock_force(clock-(1ull<<32));cf_native_scope(&q,P(),C());assert(!cf_test_armed(slot));cf_native_end();cf_test_clock_force(0);++edges;
 
 // Exact2pi reached after a positive dyadic step is retained, not modulo-collapsed.
 native_pair(0,true,1.f/60,true,3,true);native_pair(0,true,1.f/60,true,3,false);
 slot=cf_test_first_armed();assert(slot<128);uint32_t ratebits=cf_test_rate(slot);float rate;memcpy(&rate,&ratebits,4);
 cf_test_seed(slot,6.283185482025146484375-(double)rate*.9375);
 clock=catherine_announcement_frame_clock();cf_test_clock_force(((clock>>32)+1)<<32|bits(.03125f));
 unsigned savedmx=__builtin_ia32_stmxcsr();__builtin_ia32_ldmxcsr(0x1f85);cf_native_scope(&q,P(),C());assert(__builtin_ia32_stmxcsr()==0x1f85);assert(cf_test_phase(slot)==6.283185482025146484375);++edges;
 cf_native_end();cf_test_clock_force(0);__builtin_ia32_ldmxcsr(savedmx);
 
 warm_first_controls();direct_controls();
 native_pair(0,true,1.f/60,true,3,true);native_pair(0,true,1.f/60,true,3,false);
 slot=cf_test_first_armed();auto appvt=LD64((uintptr_t)m.app);ST64((uintptr_t)m.app,0);conf_tiny_base=(uintptr_t)m.app;unsigned app_reads=conf_tiny_reads;cf_native_scope(&q,P(),C());assert(conf_tiny_reads==app_reads&&!cf_test_armed(slot));conf_tiny_base=0;ST64((uintptr_t)m.app,appvt);++edges;
 for(unsigned kind=0;kind<4;++kind){native_pair(0,true,1.f/60,true,3,true);native_pair(0,true,1.f/60,true,3,false);slot=cf_test_first_armed();clock=catherine_announcement_frame_clock();uint64_t bad=kind==0?bits(.016f):kind==1?(((clock>>32)+1)<<32|0x7fc00000u):kind==2?(((clock>>32)+1)<<32|0x80000000u):(clock&0xffffffff00000000ull)|bits(.014f);cf_test_clock_force(bad);cf_native_scope(&q,P(),C());assert(!cf_test_armed(slot));cf_native_end();cf_test_clock_force(0);++edges;}
 cf_policy=false;ctor_pairs();parent_pairs();resource_pairs();cf_policy=true;
 assert(changed&&zero_holds&&first_exact&&private_calls);fclose(wire);printf("{\"passed\":true,\"actual_callback_checks\":%u,\"changed_alpha_fields\":%u,\"original_RNG_calls_preserved\":%u,\"private_sine_dispatch_calls\":%u}\n",checks,changed,sourcecalls,private_calls);fprintf(stderr,"zero holds%u firstExact%u edges%u\n",zero_holds,first_exact,edges);
}
'''
s=s.replace('_putenv_s(', 'fixture_setenv(');pos=s.index('extern \"C\" void cf_test_clock_force');s=s[:pos]+'''static void fixture_setenv(const char*k,const char*v){
#ifdef _WIN32
 _putenv_s(k,v);
#else
 setenv(k,v,1);
#endif
}
'''+s[pos:];(O/'fixture.cpp').write_text(s)
storage=(F/'storage.c').read_text()+r'''
#undef catherine_high_refresh_active
#undef catherine_native_presentation_enabled
#define catherine_high_refresh_active harness_high
#define catherine_native_presentation_enabled cf_policy_getter
#undef ST8
#undef ST16
#undef ST32
#undef ST64
#define ST8(p,v) (*(uint8_t*)alpha_memory(p)=(uint8_t)(v))
#define ST16(p,v) (*(uint16_t*)alpha_memory(p)=(uint16_t)(v))
#define ST32(p,v) cf_test_store32((uint64_t)(p),(uint32_t)(v))
#define ST64(p,v) (*(uint64_t*)alpha_memory(p)=(uint64_t)(v))
extern void cf_test_store32(uint64_t,uint32_t);
extern int cf_policy_getter(void);
static uint64_t cf_test_override;
uint64_t cf_test_clock_get(void){return cf_test_override?cf_test_override:catherine_announcement_frame_clock();}
void cf_test_clock_force(uint64_t x){cf_test_override=x;}
#define catherine_announcement_frame_clock cf_test_clock_get
#define CF_MODEL_IMPLEMENTATION 1
#include "native_confessional_model_a.h"
double cf_test_phase(unsigned i){return cf_model.slots[i].phase;}
unsigned cf_test_armed(unsigned i){return cf_model.slots[i].armed;}
unsigned cf_test_have(unsigned i){return cf_model.slots[i].have;}
unsigned cf_test_rate(unsigned i){return cf_model.slots[i].rate;}
unsigned cf_test_first_armed(void){for(unsigned i=0;i<128;++i)if(cf_model.slots[i].armed)return i;return 128;}
uint64_t cf_test_generation(void){return cf_model.generation;}
void cf_test_seed(unsigned i,double v){cf_model.slots[i].phase=v;cf_model.slots[i].armed=1;}
'''
(O/'storage.c').write_text(storage)
M=json.loads((R/'Source/build-manifest.json').read_text());cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');flags=['-O2','-ffp-contract=off','-fno-strict-aliasing','-march=x86-64-v3','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(O),'-I'+str(F)]
commands=[[cc,*flags,'-std=c11','-c',str(O/'storage.c'),'-o',str(O/'storage.obj')],[cc,*flags,'-std=c11','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-c',str(F/'publisher.c'),'-o',str(O/'publisher.obj')],[cxx,*flags,'-std=c++20',str(O/'fixture.cpp'),str(O/'storage.obj'),str(O/'publisher.obj'),*(['-Wl,/map:'+str(O/'fixture.map')]if os.name=='nt'else[]),'-o',str(O/'fixture.exe')]]
for i,cmd in enumerate(commands):
 p=subprocess.run(cmd,capture_output=True,text=True);(O/f'compile-{i}.log').write_text(p.stdout+p.stderr);assert p.returncode==0,p.stderr[-2500:]
p=subprocess.run([str(O/'fixture.exe')],cwd=O,capture_output=True,text=True);(O/'run.log').write_text(p.stdout+p.stderr);assert p.returncode==0,p.stderr[-2500:];print(p.stdout)
