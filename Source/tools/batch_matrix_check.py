"""Compare the actual batch transform against the pre-cache pipeline."""
from pathlib import Path
import json,subprocess,os
r=Path(__file__).resolve().parents[2];e=r/'Build/experiments/native-night-20261127';before=e/'before-batch-matrix'
def extract_class(text,name,new):
 start=text.index('class '+name+' {');end=text.index('\n};',start)+3
 return text[start:end].replace(name,new).replace('class '+new+' {','class '+new+' {\npublic:',1)
def tracker(text,ns):
 start=text.index('inline int native_tracker_front_mode');text=text[start:].replace('return e?std::atoi(e):0;','return std::getenv("CATHERINE_TEST_TRACKER_FRONT")?std::atoi(std::getenv("CATHERINE_TEST_TRACKER_FRONT")):1;',1)
 text=text.replace('class FlatExact131 {','class FlatExact131 {\npublic:',1).replace('class ModelInstanceTracker81 {','class ModelInstanceTracker81 {\npublic:',1)
 return 'namespace '+ns+' {\n'+text+'\n}'
classes='namespace catherine::visual {\n'
for old,new,filename in [('RigidLateSampleInterpolator','ReferenceRigid','rigid_late_sample_interpolation.h'),('CharacterPoseCoherence','ReferenceHead','character_pose_coherence.h')]:classes+=extract_class((before/filename).read_text(),old,new)+'\n'
for old,new,filename in [('RigidLateSampleInterpolator','CandidateRigid','Source/native-renderer/rigid_late_sample_interpolation.h'),('CharacterPoseCoherence','CandidateHead','Source/imports/graphics/src/nvn/character_pose_coherence.h')]:classes+=extract_class((r/filename).read_text(),old,new)+'\n'
classes+='}\n'+tracker((before/'model_tracker81.h').read_text(),'ref_tracker')+'\n'+tracker((r/'Source/native-renderer/model_tracker81.h').read_text(),'new_tracker')
engines=[]
for name,filename,heads,models,tracked in [('Reference',before/'puzzle_transform88.inc','ReferenceHead','ReferenceRigid','ref_tracker'),('Candidate',r/'Source/native-renderer/puzzle_transform88.inc','CandidateHead','CandidateRigid','new_tracker')]:
 text=filename.read_text().replace('puzzle_model_transform88(','run(')
 if name=='Reference':text=text.replace('unsigned rotation_sectors = 1) {','unsigned rotation_sectors = 1, bool batch_value = false) {')
 text=text.replace('  static catherine::visual::RigidLateSampleInterpolator models;','').replace('  static ModelInstanceTracker81 instances;','')
 text=text.replace('generic_c3_active88()','active_value').replace('character_poses()','heads').replace('puzzle_render_frame()','frame_value').replace('puzzle_render_clock()','clock_value')
 text=text.replace('catherine::visual::pose_qa_options(frame)','qa_value').replace('native_batch_matrix_mode()','mode_value').replace('native_tracker_front_mode()','front_value')
 text=text.replace('  static uint64_t batch_queries=0,batch_hits=0,batch_compared=0;','')
 engines.append('struct '+name+' {\n'+f'catherine::visual::{heads} heads; catherine::visual::{models} models; {tracked}::ModelInstanceTracker81 instances;\n'+'bool active_value=false;uint64_t frame_value=0,clock_value=0;uint32_t qa_value=0;int mode_value=0,front_value=1;uint64_t batch_queries=0,batch_hits=0,batch_compared=0;\n'+text+'\n};')
old_test=(r/'Source/tools/tracker_front_check.py').read_text();start=old_test.index('#define CHECK');end=old_test.index('int main(){',start);comparisons=old_test[start:end].replace('void compare(','void compare_tracker(')
test=r'''
#include "model_tracker81.h"
#include "rigid_late_sample_interpolation.h"
#include "character_pose_coherence.h"
#include <cstdarg>
#include <string_view>
#include <string>
#include <algorithm>
enum class ShaderStage {Vertex,Fragment};
struct ShaderInfo {ShaderStage stage=ShaderStage::Vertex;std::string hash="e16573779a2ed545";};
namespace catherine::visual {
inline std::array<std::string_view,2> world_model_shaders={"5abe931033fb4344","e16573779a2ed545"};
inline void trace_rigid_motion(uint64_t,uint64_t,uint64_t,uint64_t,uint64_t,uint64_t,const void*,const void*){}
}
namespace perf22 {enum {GenericHead,GenericTracker,GenericHistory};struct Scope {Scope(int){}};}
static void log(const char*,...){}
[[noreturn]]static void fatal(const char* s){std::fprintf(stderr,"%s\n",s);std::abort();}
CLASSES
ENGINES
COMPARISONS
static void identity(float* m,float x=0,float y=0,float z=0){for(unsigned k=0;k<16;++k)m[k]=0;m[0]=m[5]=m[10]=m[15]=1;m[3]=x;m[7]=y;m[11]=z;}
template<class C>void seed(C& c){c.active=true;for(unsigned n=0;n<4;++n){auto actor=std::make_unique<typename C::Actor>();actor->id=n+1;actor->frame=1;actor->head_valid=true;actor->ambiguous=n==2;
 for(unsigned k=0;k<103;++k){identity(actor->raw.data()+k*16,float(n*80),0,0);identity(actor->rendered.data()+k*16,float(n*80)+.1f,0,0);}identity(actor->head_inverse.data(),-float(n*80),0,0);identity(actor->head_delta.data(),.1f,0,0);c.actors.push_back(std::move(actor));}}
template<class A,class B>void compare_head(const A& a,const B& b){
 CHECK(a.head_models==b.head_models&&a.ambiguous_head_models==b.ambiguous_head_models&&a.near_head_stale==b.near_head_stale&&a.last_attachment_pruned==b.last_attachment_pruned&&a.scratch_frame==b.scratch_frame&&a.scratch_used==b.scratch_used&&a.scratch.size()==b.scratch.size()&&a.attachments.size()==b.attachments.size()&&a.actors.size()==b.actors.size()&&a.active==b.active);
 for(size_t k=0;k<a.scratch_used;++k)CHECK(!memcmp(a.scratch[k].data(),b.scratch[k].data(),64));
 for(const auto& [key,value]:a.attachments){const auto it=b.attachments.find(key);CHECK(it!=b.attachments.end());const auto& other=it->second;CHECK(value.frame==other.frame&&value.samples==other.samples&&value.stable==other.stable&&!memcmp(value.local.data(),other.local.data(),64));}
 for(size_t k=0;k<a.actors.size();++k){const auto& x=*a.actors[k];const auto& y=*b.actors[k];CHECK(x.id==y.id&&x.frame==y.frame&&x.source_key==y.source_key&&x.head_valid==y.head_valid&&x.ambiguous==y.ambiguous&&!memcmp(x.raw.data(),y.raw.data(),sizeof x.raw)&&!memcmp(x.rendered.data(),y.rendered.data(),sizeof x.rendered)&&!memcmp(x.head_delta.data(),y.head_delta.data(),64)&&!memcmp(x.head_inverse.data(),y.head_inverse.data(),64));}}
template<class A,class B>void compare_models(const A& a,const B& b){CHECK(a.last_pruned==b.last_pruned&&a.interpolated==b.interpolated&&a.resets==b.resets&&a.poses.size()==b.poses.size());for(const auto& [id,x]:a.poses){const auto it=b.poses.find(id);CHECK(it!=b.poses.end());const auto& y=it->second;CHECK(x.tick==y.tick&&x.frame==y.frame&&x.ready==y.ready&&x.has_current==y.has_current&&!memcmp(x.previous.data(),y.previous.data(),64)&&!memcmp(x.current.data(),y.current.data(),64)&&!memcmp(x.output.data(),y.output.data(),64)&&!memcmp(x.frame_input.data(),y.frame_input.data(),64));}}
int main(){Reference ref;Candidate fast,oracle;const char* batch_env=std::getenv("CATHERINE_NATIVE_BATCH_MATRIX");const bool compact=batch_env&&std::atoi(batch_env)>=3;fast.mode_value=compact?3:1;oracle.mode_value=compact?4:2;const char* front_env=std::getenv("CATHERINE_TEST_TRACKER_FRONT");ref.front_value=fast.front_value=oracle.front_value=front_env?std::atoi(front_env):1;seed(ref.heads);seed(fast.heads);seed(oracle.heads);unsigned calls=0;
 auto check=[&](const float* m,uint64_t mesh,unsigned sectors,bool batch,unsigned csr){ShaderInfo shader;const auto* input=reinterpret_cast<const uint8_t*>(m);std::array<uint8_t,64> expected,got,checked;
  _mm_setcsr(csr);const auto* a=ref.run(input,64,mesh,shader,true,sectors,batch);std::memcpy(expected.data(),a,64);const unsigned after=_mm_getcsr();const bool same=a==input;
  _mm_setcsr(csr);const auto* b=fast.run(input,64,mesh,shader,true,sectors,batch);std::memcpy(got.data(),b,64);CHECK(_mm_getcsr()==after&&expected==got);if(!batch)CHECK(same==(b==input));
  _mm_setcsr(csr);const auto* c=oracle.run(input,64,mesh,shader,true,sectors,batch);std::memcpy(checked.data(),c,64);CHECK(_mm_getcsr()==after&&expected==checked);if(!batch)CHECK(same==(c==input));
  compare_tracker(ref.instances,fast.instances);compare_tracker(ref.instances,oracle.instances);CHECK(ref.instances.front_hits==fast.instances.front_hits&&ref.instances.front_hits==oracle.instances.front_hits);compare_models(ref.models,fast.models);compare_models(ref.models,oracle.models);compare_head(ref.heads,fast.heads);compare_head(ref.heads,oracle.heads);CHECK(ref.active_value==fast.active_value&&ref.active_value==oracle.active_value);++calls;};
 for(uint64_t frame=1;frame<=100;++frame){const uint32_t fraction=std::bit_cast<uint32_t>(float(frame%4)*.25f);const uint64_t clock=(uint64_t(frame/4)<<32)|fraction|(frame%17?0x80000000u:0);ref.frame_value=fast.frame_value=oracle.frame_value=frame;ref.clock_value=fast.clock_value=oracle.clock_value=clock;ref.qa_value=fast.qa_value=oracle.qa_value=frame%23==0?2u:0u;
  for(unsigned pass=0;pass<4;++pass){if(pass==0||(pass==2&&frame%3==0)){float palette[103*16];for(unsigned n=0;n<103;++n)identity(palette+16*n,float(frame/4)*.1f,0,0);_mm_setcsr(0x1f80);ref.heads.palette(reinterpret_cast<uint8_t*>(palette),sizeof palette,frame,clock,77);_mm_setcsr(0x1f80);fast.heads.palette(reinterpret_cast<uint8_t*>(palette),sizeof palette,frame,clock,77);_mm_setcsr(0x1f80);oracle.heads.palette(reinterpret_cast<uint8_t*>(palette),sizeof palette,frame,clock,77);}
   for(unsigned n=0;n<128;++n){float m[16];identity(m,float(n%16)*100.f+float(frame/4)*.1f,float(n/16)*100.f,0);if(pass==2&&n%11==0)m[3]+=.125f;if(n%19==0)m[5]=1.1f;if(n%53==0){uint32_t bits=frame%2?0x7f801234:0x00000001;std::memcpy(m+1,&bits,4);}const unsigned csr=0x1f80|(frame%2?0x8040:0)|((frame+pass)%11==0?0x2000:0)|(n%3?0x20:0);check(m,1+n%31,1u<<(n%3),n%7!=0,csr);}}
  for(float x:{0.f,20.f,31.999f,32.f,80.f,160.f}){float m[16];identity(m,x,0,0);check(m,993,1,true,0x1fa0);check(m,993,1,true,0x1fa0);}
  if(frame%29==0){ref.instances.clear();fast.instances.clear();oracle.instances.clear();ref.models.clear();fast.models.clear();oracle.models.clear();}}
 CHECK(fast.batch_hits>1000&&oracle.batch_compared>1000);
 new_tracker::FlatExact131 direct;new_tracker::ModelKey81 key{123,{}};key.m[0]=0x3f800000;if(!compact||ref.front_value)direct.find_front(key);direct.emplace(key,19);std::array<uint8_t,64> value{};_mm_setcsr(0x1fa0);direct.remember_batch(key,19,0x80000000,7,1,value.data());CHECK(direct.batch_result(key,0x80000000,7,1));_mm_setcsr(0x1f80);CHECK(!direct.batch_result(key,0x80000000,7,1));_mm_setcsr(0x3fa0);CHECK(!direct.batch_result(key,0x80000000,7,1));_mm_setcsr(0x1fa0);CHECK(!direct.batch_result(key,0x80000000,8,1)&&!direct.batch_result(key,0x80000000,7,2));direct.clear();CHECK(!direct.batch_result(key,0x80000000,7,1));
 if(!compact||ref.front_value)direct.find_front(key);direct.emplace(key,19);direct.remember_batch(key,19,0x80000000,7,1,value.data());direct.gen=UINT32_MAX;direct.clear();CHECK(!direct.batch_result(key,0x80000000,7,1));
 new_tracker::FlatExact131 pressure;
 for(unsigned pass=0;pass<3;++pass)for(unsigned i=0;i<6144;++i){
  const unsigned n=pass&1?6143-i:i;new_tracker::ModelKey81 k{uint64_t(n)+100,{}};
  for(unsigned word=0;word<8;++word)k.m[word]=(uint64_t(n)+1)*0x9e3779b97f4a7c15ull+word;
  std::array<uint8_t,64> bytes;for(unsigned word=0;word<64;++word)bytes[word]=uint8_t(n*17+word*13);
  if(i==0&&pass==0&&(!compact||ref.front_value))pressure.find_front(k);
  _mm_setcsr(0x1fa0);const auto* cached=pressure.batch_result(k,0x80000000,9,1);
  if(cached)CHECK(!std::memcmp(cached,bytes.data(),64));
  else{pressure.emplace(k,n+1);pressure.remember_batch(k,n+1,0x80000000,9,1,bytes.data());cached=pressure.batch_result(k,0x80000000,9,1);CHECK(cached&&!std::memcmp(cached,bytes.data(),64));}
 }
 pressure.clear();
 catherine::visual::head_epoch_sequence.store(UINT64_MAX,std::memory_order_relaxed);
 fast.heads.palette(nullptr,0,100,fast.clock_value);oracle.heads.palette(nullptr,0,100,oracle.clock_value);CHECK(fast.heads.batch_head_epoch()==0&&oracle.heads.batch_head_epoch()==0&&catherine::visual::next_head_epoch()==0);
 float final_matrix[16];identity(final_matrix,900,100,0);check(final_matrix,44,1,true,0x1fa0);check(final_matrix,44,1,true,0x1fa0);
 printf("Batch matrix: %u complete pipeline/history/head/FP comparisons, %llu fast hits, %llu original-chain oracle hits passed\n",calls,(unsigned long long)fast.batch_hits,(unsigned long long)oracle.batch_compared);}
'''.replace('CLASSES',classes).replace('ENGINES','\n'.join(engines)).replace('COMPARISONS',comparisons)
out=r/'Build/batch-matrix-check';out.mkdir(exist_ok=True);source=out/'check.cpp';source.write_text(test,encoding='utf-8');m=json.loads((r/'Source/build-manifest.json').read_text());unit=next(u for u in m['units']if u['id']==198);includes=[v for v in unit['command']if v.startswith('-I')];exe=out/'check.exe'
subprocess.run([m['linker'],'-std=c++20','-O2','-march=x86-64-v3','-fms-runtime-lib=static','-DNOMINMAX','-D_CRT_SECURE_NO_WARNINGS','-DCATHERINE_HIGH_REFRESH_BUILD','-I'+str(r/'Source/native-renderer'),*includes,'-ivfsoverlay',str(r/'Source/native-renderer/selected-vfs.json'),str(source),'-o',str(exe)],cwd=r,check=True)
for selected,front,slots in [('0','1','2048')]+[('3',front,slots)for front in ('1','0')for slots in ('512','1024','2048','4096')]:
 subprocess.run([str(exe)],cwd=r,check=True,timeout=120,env={**os.environ,'CATHERINE_NATIVE_BATCH_MATRIX':selected,'CATHERINE_TEST_TRACKER_FRONT':front,'CATHERINE_NATIVE_BATCH_MATRIX_SLOTS':slots})
