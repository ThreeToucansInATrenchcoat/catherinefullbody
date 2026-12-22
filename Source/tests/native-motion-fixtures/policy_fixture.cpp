
#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <cassert>
#include <cstdio>
#include <algorithm>
extern "C" {extern std::atomic<unsigned> native_walk_active;unsigned catherine_timing_tick();int catherine_high_refresh_active();int catherine_native_walk_actor(uint64_t);uint64_t catherine_native_walk_enter(uint64_t);void catherine_native_walk_leave(uint64_t,uint64_t);int catherine_native_walk_hold_age(uint64_t);}
std::array<uint8_t,0x1000> actor{};uint64_t actor_address=uint64_t(actor.data()),registered=actor_address,cell=uint64_t(&registered);uint32_t dt_bits=0;uint8_t legacy=0;unsigned tick=0;
extern "C" uint64_t catherine_camera_render_clock(){return uint64_t(tick)<<32;}
extern "C" unsigned catherine_timing_tick(){return tick;}extern "C" uint64_t catherine_announcement_frame_clock(){return uint64_t(tick)<<32;}extern "C" int catherine_high_refresh_active(){return 1;}
std::array<uint8_t,1024> paired_block{}, clip_parent{}, clip_ctrl{}, clip_entries{}, clip_lengths{};
std::array<uint8_t,0x80040> topology{};bool topology_enabled=false;
std::array<uint8_t,0x30> story_task{};bool story_present=false;
bool puzzle_task_present=false;uint64_t puzzle_task_vt=0x7000ac1010ULL;uint32_t puzzle_task_phase=32;
uint32_t fixture_stage_id=2;
std::array<uint8_t,0x700> linked_model_a{},linked_model_b{};float linked_cell_size=150;
unsigned fixture_reads=0;
namespace {
bool fixture_puzzle_read(uint64_t p,void*out,size_t n){
 if(!puzzle_task_present)return false;
 uint64_t value=0;
 if(p==0x7000ccb640ULL)value=0x22500000ULL;
 else if(p==0x22500000ULL)value=0x22501000ULL;
 else if(p==0x7000ccb638ULL)value=0x7000ac1000ULL;
 else if(p==0x22501000ULL)value=puzzle_task_vt;
 else if(p==0x22501008ULL&&n==4){memcpy(out,&puzzle_task_phase,4);return true;}
 if(!value||n!=8)return false;memcpy(out,&value,8);return true;
}
bool fixture_linked_read(uint64_t p,void*out,size_t n){
 if(p==0x7000ccac98ULL&&n==8){uint64_t holder=uint64_t(&linked_cell_size);memcpy(out,&holder,8);return true;}
 if(p==uint64_t(&linked_cell_size)&&n==4){memcpy(out,&linked_cell_size,4);return true;}
 for(auto*model:{&linked_model_a,&linked_model_b})if(p>=uint64_t(model->data())&&p+n<=uint64_t(model->data()+model->size())){memcpy(out,(void*)p,n);return true;}
 return false;
}
bool fixture_read(uint64_t p,void* out,size_t n){++fixture_reads;if(fixture_puzzle_read(p,out,n))return true;if(fixture_linked_read(p,out,n))return true;if(p==0x7000d000b8ull&&n==8){uint64_t value=story_present?uint64_t(story_task.data()):0;memcpy(out,&value,8);return true;}if(p>=uint64_t(story_task.data())&&p+n<=uint64_t(story_task.data()+story_task.size())){memcpy(out,(void*)p,n);return true;}if((p==0x7000ac4740ULL||p==0x7000ac4960ULL)&&n==8){uint64_t getter=0x70001bf390ULL;memcpy(out,&getter,8);return true;}if(p>=uint64_t(paired_block.data())&&p+n<=uint64_t(paired_block.data()+paired_block.size())){memcpy(out,(void*)p,n);return true;}for(auto pair:{std::pair<uint64_t,uint8_t*>{0x22300000ULL,clip_parent.data()},{0x22310000ULL,clip_ctrl.data()},{0x22320000ULL,clip_entries.data()},{0x22330000ULL,clip_lengths.data()}})if(p>=pair.first&&p+n<=pair.first+1024){memcpy(out,pair.second+p-pair.first,n);return true;}if(topology_enabled){uint64_t v=0;if(p==0x7000ccac90ULL)v=0x22400000ULL;else if(p==0x22400000ULL)v=0x22401000ULL;else if(p==0x22479260ULL)v=uint64_t(topology.data());if(v&&n==8){memcpy(out,&v,8);return true;}if(p>=uint64_t(topology.data())&&p+n<=uint64_t(topology.data()+topology.size())){memcpy(out,(void*)p,n);return true;}}uint64_t tmp=0;if(p==0x7000cca5d8ULL)tmp=0x12300000ULL;else if(p==0x12300000ULL)tmp=0x12301000ULL;else if(p==0x12301668ULL)tmp=0x12302000ULL;if(tmp&&n==8){memcpy(out,&tmp,8);return true;}if((p==0x12302018ULL||p==0x1230201cULL)&&n==4){uint32_t v=p==0x12302018ULL?fixture_stage_id:1;memcpy(out,&v,4);return true;}if(p==0x7000ccadf0ULL&&n==8){std::memcpy(out,&cell,8);return true;}if(p==cell&&n==8){std::memcpy(out,&registered,8);return true;}if(p==0x7000d06360ULL&&n==1){std::memcpy(out,&legacy,1);return true;}if(p==0x70031cc1e8ULL&&n==4){std::memcpy(out,&dt_bits,4);return true;}if(p>=actor_address&&p+n<=actor_address+actor.size()){std::memcpy(out,reinterpret_cast<void*>(p),n);return true;}return false;}
}
// Match the internal-linkage fixture's helper from the production extraction.
#include "fixture-walk.cpp"
uint32_t bits(float f){uint32_t b;std::memcpy(&b,&f,4);return b;}
void put(unsigned at,uint32_t v){std::memcpy(actor.data()+at,&v,4);}uint32_t get(unsigned at){uint32_t v;std::memcpy(&v,actor.data()+at,4);return v;}

#include "native_camera_response.h"
#include "native_field_response.h"
#include "native_feedback_response.h"
#include "native_script_camera.h"
int main(int argc,char**argv){
if(argc>1&&!strncmp(argv[1],"presentation-",13)){
 const bool expected=!strcmp(argv[1],"presentation-default");
 if(!strcmp(argv[1],"presentation-disabled"))_putenv_s("CATHERINE_NATIVE_ALL_SCOPES","0");
 if(!strcmp(argv[1],"presentation-walk-disabled"))_putenv_s("CATHERINE_NATIVE_WALK","0");
 if(!strcmp(argv[1],"presentation-field-disabled"))_putenv_s("CATHERINE_NATIVE_FIELD","0");
 if(!strcmp(argv[1],"presentation-story-disabled"))_putenv_s("CATHERINE_NATIVE_STORY","0");
 for(unsigned i=0;i<300;++i){tick=i;assert(bool(catherine_native_walk_sample())==expected);assert(bool(native_presentation_active)==expected);assert(!native_walk_active&&!native_field_active&&!native_story_active);assert(!catherine_native_walk_actor(actor_address));}
 puts(expected?"PASS: remaining native presentation scopes retire history without admitting unknown actors.":"PASS: explicit presentation/scope overrides retain the comparison path.");return 0;
}
if(argc>1&&(!strcmp(argv[1],"story-default")||!strcmp(argv[1],"story-disabled"))){
 _putenv_s("CATHERINE_NATIVE_ALL_SCOPES","0");
 const bool enabled=!strcmp(argv[1],"story-default");_putenv_s("CATHERINE_NATIVE_STORY",enabled?"":"0");story_present=true;
 uint64_t vt=0x7000932c58;memcpy(story_task.data(),&vt,8);uint32_t state[5]={4,30,1,1,5};memcpy(story_task.data()+0xc,state,sizeof state);
 assert(bool(catherine_native_walk_sample())==enabled);assert(bool(native_story_active)==enabled);assert(!native_walk_active&&!native_field_active);
 for(unsigned invalid:{0u,2u,3u,~0u}){memcpy(story_task.data()+0x14,&invalid,4);assert(!catherine_native_walk_sample());}
 uint32_t phase=1;memcpy(story_task.data()+0x14,&phase,4);
 for(unsigned invalid:{0u,0x80000000u,~0u}){memcpy(story_task.data()+0x1c,&invalid,4);assert(!catherine_native_walk_sample());}
 memcpy(story_task.data()+0xc,state,sizeof state);memset(story_task.data(),0,8);assert(!catherine_native_walk_sample());memcpy(story_task.data(),&vt,8);
 auto racing=[](uint64_t address,void*out,size_t n){if(address==0x7000d000b8ull){static unsigned reads=0;if(++reads>1){uint64_t zero=0;memcpy(out,&zero,8);return true;}}return fixture_read(address,out,n);};
 assert(!catherine::native_motion::story_scope(racing));story_present=false;assert(!catherine_native_walk_sample());
 puts(enabled?"PASS: native authored-scene scope enabled by default, with typed identity/phase/lifetime guards.":"PASS: explicit authored-scene override retains legacy presentation.");return 0;
}

if(argc>1&&!strcmp(argv[1],"model-resource-disabled")){
 _putenv_s("CATHERINE_QA_NATIVE_MODELS","0");unsigned before=fixture_reads;
 for(unsigned kind=0;kind<4;++kind)catherine_qa_native_model_resource(actor_address,actor_address+0x700,kind);
 catherine_qa_native_model_observe(actor_address,0);
 assert(fixture_reads==before&&qa_native_model_count==0&&qa_native_model_resource_count==0);
 puts("PASS: disabled model QA performs no guest reads or resource publications.");return 0;
}
if(argc>1&&!strcmp(argv[1],"model-resource")){
 _putenv_s("CATHERINE_QA_NATIVE_MODELS","1");uint64_t vt=0x70009f0000,sdk=0x22300000,request_id=0x33000000;memcpy(actor.data(),&vt,8);memcpy(actor.data()+0x468,&sdk,8);memcpy(actor.data()+0x10,&request_id,8);tick=17;dt_bits=bits(1.f/240);
 auto path=[&](const char* value){memset(actor.data()+0x700,0,256);strcpy((char*)actor.data()+0x700,value);};
 auto serial=[&](){catherine_qa_native_model_observe(actor_address,0);return qa_native_model_records[(qa_native_model_count-1)%8192].resource_serial;};
 auto request=[&](const char* value){path(value);catherine_qa_native_model_resource(actor_address,actor_address+0x700,1);};
 catherine_qa_native_model_resource(actor_address,0,0);assert(serial()==0);
 request("model/event/first.GMD");assert(serial()==0); // A pending request is not the old bound resource.
 catherine_qa_native_model_resource(actor_address,sdk+8,3);assert(serial()==0); // Assignment must match the model's SDK.
 request("model/event/first.GMD");catherine_qa_native_model_resource(actor_address,sdk,3);uint64_t first=serial();assert(first);
 auto metadata=qa_native_model_resources[(qa_native_model_resource_count-1)%2048];assert(metadata.serial==first&&metadata.kind==3&&!strcmp(metadata.path,"model/event/first.GMD"));
 const auto before=actor;catherine_qa_native_model_resource(actor_address,sdk,3);assert(serial()==first&&actor==before);
 uint64_t no_request=0;memcpy(actor.data()+0x10,&no_request,8);assert(serial()==0);
 catherine_qa_native_model_resource(actor_address,0,4);assert(serial()==first);catherine_qa_native_model_resource(actor_address,sdk,3);assert(serial()==first);
 ++request_id;memcpy(actor.data()+0x10,&request_id,8);assert(serial()==0);catherine_qa_native_model_resource(actor_address,sdk,3);assert(serial()==0); // Request reuse cannot inherit the old filename even if the SDK address is unchanged.
 request("model/event/second.GMD");assert(serial()==0);sdk+=0x100;memcpy(actor.data()+0x468,&sdk,8);catherine_qa_native_model_resource(actor_address,sdk,3);uint64_t second=serial();assert(second&&second!=first);
 sdk+=0x100;memcpy(actor.data()+0x468,&sdk,8);assert(serial()==0);catherine_qa_native_model_resource(actor_address,sdk,3);assert(serial()==0); // No request can bind a stale filename.
 request("model/event/second.GMD");catherine_qa_native_model_resource(actor_address,sdk,3);uint64_t third=serial();assert(third&&third!=second);
 catherine_qa_native_model_resource(actor_address,0,2);assert(serial()==0);catherine_qa_native_model_resource(actor_address,0,0);catherine_qa_native_model_resource(actor_address,sdk,3);assert(serial()==0);
 request("model/event/first.GMD");catherine_qa_native_model_resource(actor_address,sdk,3);assert(serial()!=first);
 catherine_qa_native_model_resource(actor_address,0xdeadbeef,1);catherine_qa_native_model_resource(actor_address,sdk,3);assert(serial()==0);
 memset(actor.data()+0x700,'X',256);catherine_qa_native_model_resource(actor_address,actor_address+0x700,1);catherine_qa_native_model_resource(actor_address,sdk,3);assert(serial()==0);
 assert(qa_native_model_record_stride==sizeof(QaNativeModel));
 if(argc>3&&!strcmp(argv[3],"wrap")){const auto initial_models=qa_native_model_count.load();while(qa_native_model_count<qa_native_model_record_capacity+initial_models+17){tick=unsigned(qa_native_model_count+1);catherine_qa_native_model_observe(actor_address,0);}}
 if(argc>2){FILE*f=fopen(argv[2],"wb");assert(f);uint64_t counts[2]={qa_native_model_count.load(),qa_native_model_resource_count.load()};assert(fwrite(counts,sizeof counts,1,f)==1);uint64_t stored=(counts[0]<qa_native_model_record_capacity?counts[0]:qa_native_model_record_capacity);assert(fwrite(qa_native_model_records,sizeof(QaNativeModel),stored,f)==stored);assert(fwrite(qa_native_model_resources,sizeof(QaModelResourceRecord),counts[1],f)==counts[1]);fclose(f);}
 puts("PASS: filename model identities require completed SDK binding and preserve request/birth/retire/reuse lifetimes without guest mutation.");return 0;
}
if(argc>1&&!strcmp(argv[1],"model-observer")){
 _putenv_s("CATHERINE_QA_NATIVE_MODELS","1");uint64_t vt=0x70009f0000;memcpy(actor.data(),&vt,8);put(0x5a0,2);put(0x5d0,bits(150.f));put(0x5f0,bits(1.f));tick=17;dt_bits=bits(1.f/240);
 const auto before=actor;catherine_qa_native_model_observe(actor_address,0x700009fa20);assert(actor==before);
 assert(qa_native_model_count==1&&qa_native_model_sequence==2);const auto& row=qa_native_model_records[0];
 assert(row.sequence==1&&row.model==actor_address&&row.caller==0x700009fa20&&row.frame==17&&row.position[0]==150&&row.rotation[0]==1&&row.clip==~0u&&row.ids[0]==2);
 uint64_t parent=0x22300000,ctrl=0x22310000,unreadable_entries=0xdeadbeef;
 memcpy(actor.data()+0x468,&parent,8);memcpy(clip_parent.data()+0x70,&ctrl,8);memcpy(clip_ctrl.data()+8,&unreadable_entries,8);uint32_t id=12;memcpy(clip_ctrl.data()+0x20,&id,4);
 catherine_qa_native_model_observe(actor_address,0);assert(qa_native_model_count==2&&qa_native_model_records[1].clip==~0u);
 // Name-loaded scripted models need not have a numeric resource family.
 put(0x5a0,~0u);catherine_qa_native_model_observe(actor_address,0);assert(qa_native_model_count==3&&qa_native_model_records[2].ids[0]==~0u);
 memset(actor.data(),0,8);catherine_qa_native_model_observe(actor_address,0);assert(qa_native_model_count==3);
 puts("PASS: opt-in common-model observer captures coherent producer identity/pose and rejects invalid lifetimes without mutating the model.");return 0;
}
const bool effects_expected=argc==1||strcmp(argv[1],"effects-disabled");_putenv_s("CATHERINE_NATIVE_ENVIRONMENT",effects_expected?"":"0");_putenv_s("CATHERINE_NATIVE_VISUALS",effects_expected?"":"0");const bool field_expected=argc==1||strcmp(argv[1],"field-disabled");_putenv_s("CATHERINE_NATIVE_FIELD",argc==1?"1":field_expected?"":"0");_putenv_s("CATHERINE_NATIVE_BLOCKS","1");_putenv_s("CATHERINE_DIRECT_CHARACTERS","1");uint64_t vt=0x7000abff90ULL;memcpy(actor.data(),&vt,8);put(0x178,13);put(0x240,1);put(0x180,bits(1));native_walk_active=1;unsigned checks=0;
dt_bits=bits(1.f/240);assert(catherine_native_effects_active());assert(catherine_native_script_camera_active());assert(bool(catherine_native_environment_active())==effects_expected);assert(bool(catherine_native_visual_active())==effects_expected);assert(!catherine_native_field_enabled());native_field_active=1;assert(bool(catherine_native_field_enabled())==field_expected);
legacy=1;assert(!catherine_native_field_enabled());legacy=0;dt_bits=bits(-1);assert(!catherine_native_field_enabled());native_field_active=0;
if(argc>1){if(!effects_expected){puts("PASS: explicit native environment/scalar overrides retain the legacy paths.");return 0;}puts(field_expected?"PASS: native field enabled with no environment override.":"PASS: explicit native field override disables the candidate.");return 0;}
for(unsigned stage=0;stage<800;++stage)for(unsigned floor=0;floor<72;++floor){
 bool campaign=stage>=1&&stage<=10&&floor>=1&&floor<=16;
 assert(catherine::window_area::puzzle_stage_range(stage,floor)==campaign);
 assert(catherine::window_area::puzzle_stage_range(stage,floor,true)==(campaign||((stage==301&&floor>=1&&floor<=4)||(stage==501&&floor>=1&&floor<=11)||((stage==701||stage==702)&&floor>=1&&floor<=68))));
}
for(unsigned state:{1u,5u,0xbu,0x11u,0x21u,0xc1u,0x101u,0x281u,0x401u,0x801u,0x1001u,0x2001u,0x4081u,0x8081u,0x10001u,0x010000c1u})
for(unsigned state2:{0u,0x800u,0x10000000u,0x20000000u,0x40000000u,0x80000000u})
for(unsigned rate:{40u,60u,120u,240u,1000u}){
 put(0x18c,state);put(0x190,state2);dt_bits=bits(1.f/rate);double travel=0;unsigned ages=0;
 for(unsigned i=0;i<2*rate;i++){
  tick=unsigned(floor((i+1)*30./rate))!=unsigned(floor(i*30./rate));assert(catherine_native_walk_actor(actor_address));
  auto b=catherine_native_motion_step(actor_address,bits(1));float f;memcpy(&f,&b,4);travel+=15.75*f;ages+=!catherine_native_walk_hold_age(actor_address);assert(get(0x180)==bits(1));checks++;
 }
 assert(fabs(travel-945)<.001);assert(ages==60);
}
put(0x18c,0x2001);put(0x190,0);dt_bits=bits(0);assert(catherine_native_motion_step(actor_address,bits(1))==0);
for(float bad:{-1.f,1.f,NAN}){dt_bits=bits(bad);assert(!catherine_native_walk_actor(actor_address));assert(catherine_native_motion_step(actor_address,bits(1))==bits(1));}
dt_bits=bits(1.f/240);registered=0;assert(!catherine_native_walk_actor(actor_address));registered=actor_address;native_walk_active=0;assert(!catherine_native_walk_actor(actor_address));native_walk_active=1;legacy=1;assert(!catherine_native_walk_actor(actor_address));legacy=0;
for(unsigned rate:{30u,40u,60u,120u,240u,1000u}){
 float p=0,g=.2f,target=10;for(unsigned i=0;i<rate;++i){float candidate=p+(target-p)*g;auto b=catherine_native_camera_response(bits(p),bits(candidate),bits(g),bits(1.f/rate));memcpy(&p,&b,4);}
 assert(fabs(p-10.f*(1-pow(.8f,30)))<.0001);
}
assert(catherine_native_camera_response(bits(2),bits(3),bits(.2f),bits(0))==bits(2));
assert(catherine_native_camera_response(bits(2),bits(3),bits(.2f),bits(1.f/30))==bits(3));
assert(catherine_native_camera_response(bits(2),bits(3),bits(.2f),bits(NAN))==bits(3));
// The guest truncates wrapped headings to integers, then chooses the larger
// of proportional response and its minimum step. Compare the live continuation
// at authored boundaries, including zero-wrap and the constant-speed tail.
auto authored_yaw=[](float angle,float target,float divisor){
 double a=fmod(double(angle)+360.,360.),t=fmod(double(target)+360.,360.);
 double diff=std::remainder(double(int(t)-int(a)),360.);
 double amount=(std::max)(fabs(diff)/divisor,5.);
 if(fabs(diff)<=amount)return target;
 return float(fmod(double(angle)+copysign(amount,diff)+360.,360.));
};
for(float initial:{0.f,10.f,90.f,315.f,350.f})for(float target:{5.f,45.f,180.f,355.f})for(float divisor:{1.f,3.f,10.f,12.f}){
 std::array<float,31> reference{};reference[0]=initial;
 for(unsigned i=1;i<=30;++i)reference[i]=authored_yaw(reference[i-1],target,divisor);
 for(unsigned rate:{30u,60u,120u,240u,1000u}){
  float angle=initial;
  for(unsigned i=0;i<rate;++i){
   const float candidate=authored_yaw(angle,target,divisor);
   auto result=catherine_native_field_yaw(bits(angle),bits(target),bits(candidate),bits(divisor),bits(5),bits(1.f/rate));
   float next;memcpy(&next,&result,4);
   assert(std::abs(std::remainder(double(target)-next,360.))<=std::abs(std::remainder(double(target)-angle,360.))+.001);
   if(rate==30)assert(result==bits(candidate));angle=next;
   if(((i+1)*30)%rate==0){unsigned tick=((i+1)*30)/rate;assert(std::abs(std::remainder(double(next)-reference[tick],360.))<5.001);}
  }
 }
}
assert(catherine_native_field_yaw(bits(350),bits(10),bits(355),bits(3),bits(5),bits(0))==bits(350));
assert(catherine_native_field_yaw(bits(350),bits(10),bits(355),bits(3),bits(5),bits(NAN))==bits(355));
// A recursive native fade must match the authored 30 Hz recurrence at its
// original boundaries while producing fresh current-state values in between.
for(float duration:{.1f,.5f,1.f,2.f})for(unsigned rate:{60u,120u,240u}){
 float time=0,current=.2f,reference=.2f,reference_time=0;unsigned fresh=0;
 for(unsigned i=0;i<unsigned(duration*rate)+2;++i){
  const float prior=time;time+=1.f/rate;float authored=fminf(1.f,time/duration);
  auto b=catherine_native_feedback_gain(bits(prior),bits(time),bits(duration),bits(1.f/rate),bits(authored));float gain;memcpy(&gain,&b,4);
  float next=current+(1.f-current)*gain;fresh+=next!=current;current=next;
  if((i+1)%(rate/30)==0){reference_time+=1.f/30;float g=fminf(1.f,reference_time/duration);reference+=(1.f-reference)*g;assert(fabs(current-reference)<.00002f);}
 }
 assert(fresh>0&&fabs(current-1)<.00001f);
}
assert(catherine_native_feedback_gain(bits(.1f),bits(.1f),bits(1),bits(0),bits(.1f))==0);
assert(catherine_native_feedback_gain(bits(.1f),bits(.2f),bits(1),bits(NAN),bits(.2f))==bits(.2f));



for(float duration:{.1f,.5f,1.f,2.f})for(unsigned rate:{60u,120u,240u}){
 float time=0,current=.2f,reference=.2f,reference_time=0;
 for(unsigned i=0;i<unsigned(duration*rate)+2;++i){
  const float prior=time;time+=1.f/rate;float authored=fminf(1.f,time/duration);
  auto b=catherine_native_feedback_double_gain(bits(prior),bits(time),bits(duration),bits(1.f/rate),bits(authored));float gain;memcpy(&gain,&b,4);
  float desired=current+(1-current)*gain;current+=(desired-current)*gain;
  if((i+1)%(rate/30)==0){reference_time+=1.f/30;float g=fminf(1.f,reference_time/duration);float target=reference+(1-reference)*g;reference+=(target-reference)*g;assert(fabs(current-reference)<.00002f);}
 }
 assert(fabs(current-1)<.00001f);
}

// Byte properties retain fractional producer state so high refresh cannot
// stall a small fade. Compare with independent authored float/byte rounding.
for(unsigned rate:{30u,60u,120u,240u})for(float gain:{.05f,.1f,.2f,.5f}){
 CatherineNativeByteResponse state{};uint32_t value=0x634521,reference=value;
 const float target[3]={1,.3f,.6f};
 for(unsigned i=0;i<rate*2;++i){
  value=catherine_native_byte_response(&state,value,target,gain,1.f/rate);
  if((i+1)%(rate/30)==0){
   uint32_t next=0;
   for(unsigned ch=0;ch<3;++ch){float v=float((reference>>(ch*8))&255)/255.f;v+=(target[ch]-v)*gain;next|=(uint32_t)(v*255.f)<<(ch*8);}
   reference=next;
   for(unsigned ch=0;ch<3;++ch)assert(abs(int((reference>>(ch*8))&255)-int((value>>(ch*8))&255))<=1);
  }
 }
 uint32_t held=value;assert(catherine_native_byte_response(&state,value,target,gain,0)==held);
 assert(catherine_native_byte_response(&state,value,target,gain,NAN)==held);
 assert(catherine_native_byte_response(&state,0x123456,target,gain,0)==0x123456);
}

uint64_t model=actor_address+0x800;memcpy(actor.data()+0x20,&model,8);put(0xec,2);
for(unsigned rate:{40u,60u,120u,240u,1000u}){
 catherine_native_block_forget(actor_address);dt_bits=bits(1.f/rate);unsigned age=0;double distance=0;
 for(unsigned i=0;i<2*rate;i++){
  ++native_walk_frames;
  age=catherine_native_block_advance(actor_address,age,14);
  unsigned repeated=catherine_native_block_advance(actor_address,age,14);assert(age==repeated);
  auto phase_bits=catherine_native_block_phase(actor_address,age);float phase;memcpy(&phase,&phase_bits,4);assert(fabs(phase-(std::min)(14.,(i+1)*30./rate))<.0001);
  auto step_bits=catherine_native_block_step(actor_address,bits(15));float step;memcpy(&step,&step_bits,4);distance+=step;
  assert(catherine_native_block_step(actor_address,bits(15))==0);
 }
 assert(age==60);assert(fabs(distance-900)<.001);
 uint64_t list[4]{};assert(catherine_native_block_list(list,4)==1&&list[0]==actor_address);
 catherine_native_block_forget(actor_address);assert(catherine_native_block_list(list,4)==0);
}

// Extra render updates must obey the native puzzle pause, including Rapunzel.
// The frame delta remains positive in its pause menu, so dt alone is not a gate.
puzzle_task_present=true;tick=0;dt_bits=bits(1.f/60);put(0xec,0x80);
catherine_native_block_note(actor_address);assert(catherine_native_block_active());
puzzle_task_phase=34;assert(!catherine_native_block_active());
uint64_t paused_blocks[4]{};assert(catherine_native_block_list(paused_blocks,4)==0);
puzzle_task_phase=32;assert(catherine_native_block_active());
assert(catherine_native_block_list(paused_blocks,4)==1);
puzzle_task_phase=34;puzzle_task_vt=0;assert(catherine_native_block_active());
puzzle_task_present=false;

// A Rapunzel linked piece remains rigid when its lower row leaves the grid
// and becomes freefall while an upper member still uses one-cell settling.
// Only authored cell offsets survive, and the anchor transform is read live.
{
 auto write32=[](uint8_t*p,unsigned off,uint32_t value){memcpy(p+off,&value,4);};
 auto write64=[](uint8_t*p,unsigned off,uint64_t value){memcpy(p+off,&value,8);};
 const uint64_t lower=actor_address,upper=uint64_t(paired_block.data());
 const uint64_t lm=uint64_t(linked_model_a.data()),um=uint64_t(linked_model_b.data());
 write64(actor.data(),0,0x7000ac0c40ULL);write64(paired_block.data(),0,0x7000ac0c40ULL);
 write64(actor.data(),0x20,lm);write64(paired_block.data(),0x20,um);
 write64(linked_model_a.data(),0,0x70009f5a10ULL);write64(linked_model_b.data(),0,0x70009f5a10ULL);
 auto place=[&](uint8_t*p,float y){write32(p,0x5d0,bits(900));write32(p,0x5d4,bits(y));write32(p,0x5d8,bits(450));};
 auto flags=[&](unsigned low,unsigned high){write32(actor.data(),0xec,low);write32(paired_block.data(),0xec,high);};
 actor[0xf0]=paired_block[0xf0]=1;put(0x10c,1);write32(paired_block.data(),0x10c,2);flags(1,1);
 fixture_stage_id=701;catherine_native_block_note(lower);catherine_native_block_note(upper);
 // Remix 21: even if the moving transforms reach the end between ticks,
 // a linked push must not publish a cell until the ordered block pass.
 flags(0x10100006,0x10100006);
 for(unsigned rate:{60u,117u,240u}){
  dt_bits=bits(1.01f/rate);
  unsigned age=0;
  for(unsigned frame=0;age<11&&frame<rate;++frame){
   tick=frame==0||frame*30/rate!=(frame-1)*30/rate;
   ++native_walk_frames;
   unsigned next=catherine_native_block_advance(lower,age,11);
   assert(next==age+tick);
   assert(catherine_native_block_advance(upper,age,11)==next);
   age=next;
  }
  assert(age==11);
 }
 // Remix 22: a cracked block resting on a linked piece moves with it.
 // The unlinked block must not vacate its cell on a later render frame.
 catherine_native_block_forget(upper);
 paired_block[0xf0]=0;
 write32(paired_block.data(),0xe0,3);
 dt_bits=bits(1.f/60);
 for(unsigned frame=0;frame<21;++frame){
  tick=frame%2==0;++native_walk_frames;
  unsigned age=(frame+1)/2;
  assert(catherine_native_block_advance(lower,age,11)==age+tick);
  assert(catherine_native_block_advance(upper,age,11)==age+tick);
 }
 paired_block[0xf0]=actor[0xf0];
 write32(paired_block.data(),0xe0,0);
 flags(0x20,0x20);catherine_native_block_note(lower);catherine_native_block_note(upper);
 uint32_t xyz[3]{};uint64_t group[4]{};assert(!catherine_native_block_group_position(upper,xyz));
 actor[0xf0]=0;flags(0x80,0x20);put(0x10c,~0u);write32(paired_block.data(),0x10c,0);
 place(linked_model_a.data(),-157.5f);place(linked_model_b.data(),-15);
 catherine_native_block_note(lower);catherine_native_block_note(upper);
 assert(catherine_native_block_group_list(group,4)==1&&group[0]==upper);
 assert(catherine_native_block_group_position(upper,xyz)&&xyz[1]==bits(-7.5f));
 place(linked_model_a.data(),-165);assert(catherine_native_block_group_position(upper,xyz)&&xyz[1]==bits(-15));
 flags(0x80,1);assert(catherine_native_block_group_list(group,4)==1); // between settling cells
 // Remix 34: the purple platform catches the upper cells while the
 // original anchor falls beyond the bottom of the board.
 write32(paired_block.data(),0x10c,2);place(linked_model_a.data(),-1500);
 assert(catherine_native_block_group_position(upper,xyz)&&xyz[1]==bits(300));
 write32(paired_block.data(),0x10c,0);
 paired_block[0xf0]=0;flags(0x80,0x80);catherine_native_block_note(upper);
 place(linked_model_a.data(),-180);assert(catherine_native_block_group_position(upper,xyz)&&xyz[1]==bits(-30)); // upper also enters freefall
 puzzle_task_present=true;puzzle_task_vt=0x7000ac1010ULL;puzzle_task_phase=34;
 assert(!catherine_native_block_group_list(group,4)&&!catherine_native_block_group_position(upper,xyz));
 puzzle_task_phase=32;assert(catherine_native_block_group_position(upper,xyz));puzzle_task_present=false;
 write64(actor.data(),0x20,um);assert(!catherine_native_block_group_position(upper,xyz));write64(actor.data(),0x20,lm);
 flags(1,1);assert(!catherine_native_block_group_list(group,4)); // landing retires the fall binding
 flags(0x80,0x20);assert(!catherine_native_block_group_position(upper,xyz));
 fixture_stage_id=2;assert(!catherine_native_block_group_list(group,4)); // campaign unchanged
 fixture_stage_id=701;actor[0xf0]=paired_block[0xf0]=0;
 catherine_native_block_note(lower);catherine_native_block_note(upper);
 assert(!catherine_native_block_group_list(group,4)); // solo blocks unchanged
 fixture_stage_id=2;catherine_native_block_forget(lower);catherine_native_block_forget(upper);
 memcpy(actor.data()+0x20,&model,8);
}

// Settling creates and advances its first authored step in the same stage
// transaction. Seven successive one-cell drops must not acquire seven extra
// simulation ticks at high refresh. Slides retain their separate clip clock.
put(0xec,0x20);
for(unsigned rate:{60u,120u,240u,1000u})for(unsigned jitter:{0u,1u}){
 catherine_native_block_forget(actor_address);dt_bits=bits(1.f/rate);
 for(unsigned cell_drop=0;cell_drop<7;++cell_drop){
  put(0x10c,100-cell_drop);unsigned age=0,committed=~0u,fresh_poses=0;float previous=0;
  for(unsigned frame=0;frame<=rate/3+2;++frame){
   tick=frame==0||(frame*30/rate!=(frame-1)*30/rate);++native_walk_frames;
   dt_bits=bits((jitter?(frame%3?.998f:.999f):1.f)/rate);
   age=catherine_native_block_advance(actor_address,age,10);
   const unsigned same=catherine_native_block_advance(actor_address,age,10);assert(same==age);
   auto phase_bits=catherine_native_block_phase(actor_address,age);float phase;memcpy(&phase,&phase_bits,4);
   if(frame==0)assert(fabs(phase-1.f)<.00001f);
   fresh_poses+=phase!=previous;assert(phase>=previous&&phase<=10);previous=phase;
   if(tick&&age>9){committed=frame;break;}
  }
  assert(committed!=~0u);assert(fabs(double(committed)/rate-.3)<=1./rate+.00001);
  assert(fresh_poses>=rate/4);
 }
}
tick=0;put(0xec,2);

registered=0;native_walk_active=1;put(0x18c,0x2001);put(0x190,0);put(0x178,13);put(0x240,1);dt_bits=bits(1.f/240);
// Native turn: quarter turn must take the authored time, including the last partial step.
registered=actor_address;uint64_t player_vt=0x7000abff90ULL;memcpy(actor.data(),&player_vt,8);put(0x18c,0x10001);put(0x118,bits(90));put(0x880,3);
for(unsigned rate:{40u,60u,120u,240u,1000u}){
 turns.clear();put(0x87c,0);dt_bits=bits(1.f/rate);double rotation=0;unsigned frames=0;
 while(get(0x87c)<3){++native_walk_frames;auto b=catherine_native_turn_step(actor_address,bits(30));float f;memcpy(&f,&b,4);rotation+=f;put(0x87c,catherine_native_turn_advance(actor_address,get(0x87c)));assert(++frames<rate);}
 assert(fabs(rotation-90)<.001);assert(fabs(double(frames)/rate-.1)<=1./rate+.0001);
}
registered=0;put(0x18c,0x2001);dt_bits=bits(1.f/240);
for(uint64_t sheep_vt:{0x7000ac46e0ULL,0x7000ac4900ULL}){
 memcpy(actor.data(),&sheep_vt,8);catherine_direct_character_note(actor_address);assert(catherine_native_walk_actor(actor_address));
 ++native_walk_frames;uint64_t list[4]{};assert(catherine_direct_character_list(list,4)==1&&list[0]==actor_address);assert(catherine_direct_character_list(list,4)==0);
 uint64_t bad_model=model+64;memcpy(actor.data()+0x20,&bad_model,8);assert(!catherine_direct_character_actor(actor_address));memcpy(actor.data()+0x20,&model,8);
 catherine_direct_character_forget(actor_address);assert(!catherine_direct_character_actor(actor_address));
 }
// Actual policy: one live clip clock owns the slide, and the actor stays busy
// until the native block has committed even if its old rounded age expired.
registered=actor_address;native_walk_active=1;memcpy(actor.data(),&player_vt,8);put(0x18c,0xb);put(0x240,1);
uint64_t pb=uint64_t(paired_block.data());memcpy(paired_block.data(),&player_vt,8);memcpy(paired_block.data()+0x20,&model,8);memcpy(paired_block.data()+0x368,&actor_address,8);memcpy(actor.data()+0x700,&pb,8);
uint64_t pp=0x22300000ULL,cc=0x22310000ULL,ee=0x22320000ULL,ll=0x22330000ULL;memcpy(actor.data()+0x800+0x468,&pp,8);memcpy(clip_parent.data()+0x70,&cc,8);memcpy(clip_ctrl.data()+8,&ee,8);memcpy(actor.data()+0xd8,&ll,8);
uint32_t clip_id=2,flags=2;memcpy(clip_ctrl.data()+0x20,&clip_id,4);memcpy(paired_block.data()+0xec,&flags,4);float clip_length=.5f;memcpy(clip_lengths.data()+8,&clip_length,4);
blocks.clear();float elapsed=.25f;memcpy(clip_entries.data()+4,&elapsed,4);++native_walk_frames;
unsigned paired_age=catherine_native_block_advance(pb,0,14);assert(paired_age==7);assert(!catherine_native_interaction_ready(actor_address,1));
elapsed=.49f;memcpy(clip_entries.data()+4,&elapsed,4);++native_walk_frames;paired_age=catherine_native_block_advance(pb,paired_age,14);assert(paired_age==13);assert(!catherine_native_interaction_ready(actor_address,1));
elapsed=.5f;memcpy(clip_entries.data()+4,&elapsed,4);++native_walk_frames;paired_age=catherine_native_block_advance(pb,paired_age,14);assert(paired_age==14);assert(!catherine_native_interaction_ready(actor_address,1));
flags=1;memcpy(paired_block.data()+0xec,&flags,4);assert(catherine_native_interaction_ready(actor_address,1));assert(!catherine_native_interaction_ready(actor_address,0));
// The block drops its owner at visual commit, before deferred grid publication.
// Preserve the validated transaction owner and reject stale cell occupancy.
topology_enabled=true;std::array<int32_t,3> old_grid{5,15,11},new_grid{4,15,11};memcpy(paired_block.data()+0x120,old_grid.data(),12);memcpy(paired_block.data()+0x108,new_grid.data(),12);
uint64_t zero=0;memcpy(paired_block.data()+0x368,&zero,8);auto old_cell=topology.data()+0x38+15*0x2800+11*0x280+5*0x28;auto new_cell=old_cell-0x28;memcpy(old_cell+0x18,&pb,8);
assert(!catherine_native_interaction_ready(actor_address,1));memcpy(new_cell+0x18,&pb,8);memcpy(new_cell+0x10,&flags,4);assert(!catherine_native_interaction_ready(actor_address,1));memcpy(old_cell+0x18,&zero,8);assert(catherine_native_interaction_ready(actor_address,1));

// Rapunzel kind4 has a long block slide and a short, separate effort clip.
// Preserve its native actor release while the block consumes its real duration.
fixture_stage_id=701;flags=2;memcpy(paired_block.data()+0xec,&flags,4);
uint32_t special_kind=4;memcpy(paired_block.data()+0xe0,&special_kind,4);
memcpy(paired_block.data()+0x368,&actor_address,8);elapsed=clip_length=.4f;
memcpy(clip_entries.data()+4,&elapsed,4);memcpy(clip_lengths.data()+8,&clip_length,4);
dt_bits=bits(1.f/60);unsigned special_age=0;
for(unsigned frame=0;frame<90;++frame){
 ++native_walk_frames;special_age=catherine_native_block_advance(pb,special_age,45);
 assert(catherine_native_interaction_ready(actor_address,1));
 if(frame==23)assert(special_age==12); // effort has ended, block has not
}
assert(special_age==45);
fixture_stage_id=2;++native_walk_frames;
special_age=catherine_native_block_advance(pb,0,45);assert(special_age==45);
assert(!catherine_native_interaction_ready(actor_address,1)); // campaign policy unchanged
special_kind=0;memcpy(paired_block.data()+0xe0,&special_kind,4);

// Camera keys are evaluated from script time, without rendered pose history.
for(unsigned rate:{30u,60u,120u,240u,1000u}){
 CatherineNativeScriptCamera camera{};double phase=0;
 for(unsigned frame=0;frame<rate*2;++frame){
  unsigned logical=(unsigned)floor(double(frame)*30/rate+1e-6);
  assert(catherine_native_script_phase(&camera,1,2,25,200,logical,frame,1.f/rate,&phase));
  assert(fabs(phase-double(frame)*30/rate)<.0001);
 }
 double held=phase;assert(catherine_native_script_phase(&camera,1,2,25,200,camera.frame,camera.epoch+1,0,&phase));assert(phase==held);
 // An interruption omits producer calls; resume advances one live delta only.
 const auto interrupted_frame=camera.frame,interrupted_epoch=camera.epoch;
 assert(catherine_native_script_phase(&camera,1,2,25,200,interrupted_frame,interrupted_epoch+1200,0,&phase));
 assert(phase==held);
 assert(catherine_native_script_phase(&camera,1,2,25,200,interrupted_frame,interrupted_epoch+1201,1.f/rate,&phase));
 assert(fabs(phase-held-30./rate)<.00001);


 assert(catherine_native_script_phase(&camera,1,2,25,200,0,camera.epoch+1,1.f/rate,&phase)&&phase==0);
 catherine_native_script_reset(&camera,99);assert(camera.valid);
 catherine_native_script_reset(&camera,1);assert(!camera.valid);
 assert(catherine_native_script_phase(&camera,1,2,25,200,0,interrupted_epoch+1202,1.f/rate,&phase)&&phase==0);

 assert(catherine_native_script_phase(&camera,1,3,25,200,8,camera.epoch+1,1.f/rate,&phase)&&phase==8);
 assert(!catherine_native_script_phase(&camera,1,3,25,200,8,0,-1,&phase));
}
uint32_t ka[11]{},kb[11]{},kr[11]{};for(unsigned i=0;i<11;++i){ka[i]=bits(float(i));kb[i]=bits(float(i+10));}
assert(catherine_native_script_keys(ka,kb,.25,kr));for(unsigned i:{0u,1u,2u,3u,4u,5u,9u,10u})assert(kr[i]==bits(i+2.5f));for(unsigned i:{6u,7u,8u})assert(kr[i]==ka[i]);
// Exercise the production byte publication wrapper, not only its kernel.
// Epoch, model reuse, external writes and mode reset must not share a fade.
uint64_t boss_vt=0x7000ac2fd0ULL;memcpy(actor.data(),&boss_vt,8);
for(unsigned rate:{60u,120u,240u}){
 native_environments.clear();dt_bits=bits(1.f/rate);unsigned source=0,reference=0;
 for(unsigned frame=1;frame<=rate*3;frame++){
  tick=frame;
  source=catherine_native_environment_brightness(actor_address,source,150,bits(.1f));
  assert(catherine_native_environment_brightness(actor_address,source,150,bits(.1f))==source);
  if(frame%(rate/30)==0){reference=(unsigned)(float(reference)+(150.f-reference)*.1f);assert(abs(int(source)-int(reference))<=1);}
 }
 dt_bits=0;++tick;assert(catherine_native_environment_brightness(actor_address,source,150,bits(.1f))==source);
 dt_bits=bits(1.f/rate);unsigned changed=catherine_native_environment_brightness(actor_address,220,150,bits(.1f));assert(changed>210&&changed<=220);
 uint64_t reused_model=model+64;memcpy(actor.data()+0x20,&reused_model,8);++tick;
 assert(catherine_native_environment_brightness(actor_address,0,150,bits(.1f))<16);
 memcpy(actor.data()+0x20,&model,8);catherine_native_environment_reset(actor_address);assert(!native_environments.count(actor_address));
 assert(catherine_native_environment_brightness(actor_address,256,150,bits(.1f))==256);
 assert(!native_environments.count(actor_address));
}
// A paused dispatcher may omit the callback altogether for many render epochs.
// Retain both fractional property responses, with no accumulated catch-up time.
for(unsigned rate:{60u,120u,240u}){
 native_environments.clear();tick=10;dt_bits=bits(1.f/rate);
 const float target[3]={1,.7f,.4f};
 unsigned colour=catherine_native_environment_rgb(actor_address,0,bits(.7f),bits(.4f),bits(.1f));
 unsigned brightness=catherine_native_environment_brightness(actor_address,0,150,bits(.1f));
 auto held=native_environments.at(actor_address);assert(held.rgb.phase>0&&held.brightness.phase>0);
 tick+=1200;dt_bits=0;
 assert(catherine_native_environment_brightness(actor_address,brightness,150,bits(.1f))==brightness);
 assert(catherine_native_environment_rgb(actor_address,colour,bits(.7f),bits(.4f),bits(.1f))==colour);
 assert(native_environments.at(actor_address).rgb.phase==held.rgb.phase);
 assert(native_environments.at(actor_address).brightness.phase==held.brightness.phase);
 ++tick;dt_bits=bits(1.f/rate);
 const auto rgb_expected=catherine_native_byte_response(&held.rgb,colour,target,.1f,1.f/rate);
 const float display[3]={150.f/255,150.f/255,150.f/255};
 const auto brightness_expected=catherine_native_byte_response(&held.brightness,brightness*0x10101u,display,.1f,1.f/rate)&255;
 assert(catherine_native_environment_rgb(actor_address,colour,bits(.7f),bits(.4f),bits(.1f))==rgb_expected);
 assert(catherine_native_environment_brightness(actor_address,brightness,150,bits(.1f))==brightness_expected);
}
// A one-render logical 30->10 handoff must preserve a whole authored impulse.
for(unsigned rate:{30u,60u,120u,240u,1000u}){
 CatherineNativeFallImpulse impulse{};double distance=0;
 for(unsigned frame=0;frame<rate;frame++){
  const float step=catherine_native_fall_impulse(&impulse,frame==0?30.f:10.f,1.f/rate);
  assert(step>0);distance+=step;
  const double elapsed=double(frame+1)/rate;
  assert(fabs(distance-(300.*elapsed+600.*fmin(elapsed,1./30.)))<.00005);
 }
 assert(fabs(distance-320.)<.00005);
 const auto held=impulse;assert(catherine_native_fall_impulse(&impulse,10.f,0)==0);
 assert(impulse.remaining==held.remaining);
}
// Brightness may publish first; RGB needs its own once-per-frame epoch.
// A real external colour write in that frame must also start a new response.
for(unsigned rate:{60u,120u,240u}){
 native_environments.clear();dt_bits=bits(1.f/rate);unsigned colour=0,brightness=0;
 CatherineNativeByteResponse expected{};const float target[3]={1.f,.7f,.4f};
 for(unsigned frame=1;frame<=rate;frame++){
  tick=frame;
  brightness=catherine_native_environment_brightness(actor_address,brightness,150,bits(.1f));
  const auto reference=catherine_native_byte_response(&expected,colour,target,.1f,1.f/rate);
  colour=catherine_native_environment_rgb(actor_address,colour,bits(.7f),bits(.4f),bits(.1f));
  assert(colour==reference);
  assert(catherine_native_environment_rgb(actor_address,colour,bits(.7f),bits(.4f),bits(.1f))==colour);
 }
 const unsigned external=0x804020u;
 const auto reference=catherine_native_byte_response(&expected,external,target,.1f,1.f/rate);
 assert(catherine_native_environment_rgb(actor_address,external,bits(.7f),bits(.4f),bits(.1f))==reference);
 catherine_native_environment_reset(actor_address);
}
tick=0;memcpy(actor.data(),&player_vt,8);
assert(catherine_native_environment_brightness(actor_address,12,150,bits(.1f))==12);
assert(!native_environments.count(actor_address));
// Production fall wrapper: exact owner signature, duplicate-frame reads,
// paused time, model reuse and a lost lifetime must not share impulse time.
put(0x18c,0x801);put(0x190,0);put(0x178,11);put(0x240,1);
for(unsigned rate:{60u,120u,240u}){
 native_fall_impulses.clear();dt_bits=bits(1.f/rate);double distance=0;
 for(unsigned frame=0;frame<rate;frame++){
  tick=1000+frame;put(0x190,frame==0?0:1);const auto source=bits(frame==0?30.f:10.f);
  const auto result=catherine_native_fall_step(actor_address,source);
  assert(catherine_native_fall_step(actor_address,source)==result);
  float step;memcpy(&step,&result,4);distance+=step;
 }
 assert(fabs(distance-320.)<.0001);
 ++tick;dt_bits=0;assert(catherine_native_fall_step(actor_address,bits(10.f))==0);
 dt_bits=bits(1.f/rate);uint64_t replacement=model+64;memcpy(actor.data()+0x20,&replacement,8);++tick;
 {const auto b=catherine_native_fall_step(actor_address,bits(30.f));float v;memcpy(&v,&b,4);assert(fabs(v-30.f*30.f/rate)<.00002);}
 // Missing producer frames represent a suspended stage, not a new fall.
 tick+=3;{const auto b=catherine_native_fall_step(actor_address,bits(10.f));float v;memcpy(&v,&b,4);assert(fabs(v-30.f*30.f/rate)<.00002);}
 memcpy(actor.data()+0x20,&model,8);
}
native_fall_impulses.clear();put(0x190,0);dt_bits=bits(1.f/240);tick=2000;
catherine_native_fall_step(actor_address,bits(30.f));assert(native_fall_impulses.count(actor_address));
catherine_direct_character_forget(actor_address);assert(!native_fall_impulses.count(actor_address));
++tick;catherine_native_fall_step(actor_address,bits(30.f));assert(native_fall_impulses.count(actor_address));
put(0x18c,0);put(0x178,12);catherine_native_fall_lifetime(actor_address);assert(!native_fall_impulses.count(actor_address));

printf("PASS %u native movement evaluations across states, input flags and frame rates; normal speed, authored counters, pause and invalid lifetime/delta guards. Camera, field yaw and recursive fade response timing passed.\n",checks);
}
