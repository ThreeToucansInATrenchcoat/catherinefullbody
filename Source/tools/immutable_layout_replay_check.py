"""Extract actual record/replay layout bodies and compare with original arrays."""
from pathlib import Path
import json,os,subprocess
r=Path(__file__).resolve().parents[2];e=r/'Build/experiments/native-night-20261127';out=r/'Build/immutable-layout-replay';out.mkdir(exist_ok=True)
record=(r/'Source/native-renderer/nvn_cmd_native_targets.cpp').read_text(encoding='utf-8')
a=record.index('    bool immutable_layout=false;');b=record.index('    if(dedup){',a);candidate_record=record[a:b]
reference_record=(r/'Source/tests/native-renderer/layout_record_reference.inc').read_text(encoding='utf-8')
replay=(r/'Source/native-renderer/nvn_draw_state_native_layout_memo.cpp').read_text(encoding='utf-8')
a=replay.index('        case Cmd::BindVertexAttribs: {');b=replay.index('        case Cmd::BindBlendState:',a);candidate_replay=replay[a:b]
reference_replay=(r/'Source/tests/native-renderer/layout_replay_reference.inc').read_text(encoding='utf-8')
test=r'''
#include <algorithm>
#include <memory>
#include <stdexcept>
#include <cstdio>
#include "nvn_draw_state.h"
#include "native_replay_layout.h"
#include "native_layout_memo.h"
namespace nx {void log(const char*,...){} [[noreturn]]void fatal(const char* what,...){throw std::runtime_error(what);}}
using namespace nx;using namespace nx::nvn;
using namespace nx::nvn::replay;
struct CB {std::shared_ptr<CmdList> recording=std::make_shared<CmdList>();uint64_t blob_count=0;const CmdList* memo93_list=nullptr;uint32_t memo93[64]{};CB(){std::fill(std::begin(memo93),std::end(memo93),UINT32_MAX);}};
struct OriginalList {std::vector<std::vector<uint8_t>> blobs;};
struct OriginalCB {std::shared_ptr<OriginalList> recording=std::make_shared<OriginalList>();uint64_t blob_count=0;const OriginalList* memo93_list=nullptr;uint32_t memo93[64]{};OriginalCB(){std::fill(std::begin(memo93),std::end(memo93),UINT32_MAX);}};
Cmd record_candidate(CB* cb,Cmd cmd,const void* blob,size_t size){CANDIDATE_RECORD return cmd;}
Cmd record_reference(OriginalCB* cb,Cmd cmd,const void* blob,size_t size){REFERENCE_RECORD return cmd;}
struct OriginalState {std::vector<VertexAttrib> attribs;std::vector<VertexStream> streams;};
void replay_candidate(State& s,const Cmd& c,const CmdList& list){
auto blob=[&](size_t size)->const uint8_t*{return c.blob<list.blobs.size()&&list.blobs[c.blob].size()>=size?list.blobs[c.blob].data():nullptr;};
switch(c.op){CANDIDATE_REPLAY default:break;}}
void replay_reference(OriginalState& s,const Cmd& c,const OriginalList& list){
auto blob=[&](size_t size)->const uint8_t*{return c.blob<list.blobs.size()&&list.blobs[c.blob].size()>=size?list.blobs[c.blob].data():nullptr;};
switch(c.op){REFERENCE_REPLAY default:break;}}
void check(bool value){if(!value)std::abort();}
void same(const State& s,const OriginalState& o){
check(s.attribs.size()==o.attribs.size()&&s.streams.size()==o.streams.size());
check(o.attribs.empty()||!std::memcmp(s.attribs.data(),o.attribs.data(),o.attribs.size()*sizeof(VertexAttrib)));
check(o.streams.empty()||!std::memcmp(s.streams.data(),o.streams.data(),o.streams.size()*sizeof(VertexStream)));
}
int main(){
 State s,saved;OriginalState o,old_saved;CB c;OriginalCB r;
 unsigned events=0,pooled=0,fallback=0;
 for(unsigned batch=0;batch<70;++batch){
  std::vector<Cmd> commands,original;
  // Two separate callbacks, including zero counts and mutation between them.
  for(unsigned n=0;n<200;++n){
   VertexAttrib attrs[32]{};VertexStream streams[32]{};
   uint32_t count=(n+batch)%33;
   for(unsigned k=0;k<32;++k){attrs[k]={(n%7)+1,k*8,n%3};streams[k]={16+(n%5)*4,k%2};}
   Cmd a{Cmd::BindVertexAttribs};a.n=count;
   commands.push_back(record_candidate(&c,a,attrs,size_t(count)*sizeof(*attrs)));
   original.push_back(record_reference(&r,a,attrs,size_t(count)*sizeof(*attrs)));
   attrs[0].offset=0xffabcdef; // Existing recorded state must own its snapshot.
   Cmd b{Cmd::BindVertexStreams};b.n=(count+5)%33;
   commands.push_back(record_candidate(&c,b,streams,size_t(b.n)*sizeof(*streams)));
   original.push_back(record_reference(&r,b,streams,size_t(b.n)*sizeof(*streams)));
   check(c.blob_count==r.blob_count&&commands[commands.size()-2].blob==original[original.size()-2].blob&&commands.back().blob==original.back().blob);
   streams[0].stride=0xdeadbeef;
  }
  // Lists inherit state and may be called repeatedly. Captured/restored State
  // must own an immutable view or its own independent fallback vector.
  for(unsigned repeat=0;repeat<2;++repeat)for(unsigned n=0;n<commands.size();++n){
   replay_candidate(s,commands[n],*c.recording);replay_reference(o,original[n],*r.recording);same(s,o);++events;
   pooled+=commands[n].a[3]==experimental_layout::command_tag;
   fallback+=commands[n].a[3]!=experimental_layout::command_tag;
   if(n%31==0){saved=s;old_saved=o;}if(n%47==0){s=saved;o=old_saved;same(s,o);}
  }
  if(experimental_layout::mode()==2)for(const auto& cmd:commands)if(cmd.a[3]==experimental_layout::command_tag){
   auto& bytes=c.recording->blobs[cmd.blob].mutable_values();bytes[0]^=1;bool caught=false;
   try{replay_candidate(s,cmd,*c.recording);}catch(const std::runtime_error&){caught=true;}
   bytes[0]^=1;check(caught);break;
  }
  c.blob_count=0;r.blob_count=0;
 }
 // Fill the real bounded pool and confirm that new layouts retain original
 // blobs, while all previously published IDs continue to resolve.
 for(unsigned n=0;n<4300;++n){VertexAttrib attr[3]{{1,0,0},{2,100000+n,1},{3,8,2}};Cmd a{Cmd::BindVertexAttribs};a.n=3;
  auto candidate=record_candidate(&c,a,attr,sizeof attr),reference=record_reference(&r,a,attr,sizeof attr);
  replay_candidate(s,candidate,*c.recording);replay_reference(o,reference,*r.recording);same(s,o);++events;
  fallback+=candidate.a[3]!=experimental_layout::command_tag;
 }
 if(experimental_layout::mode())check(pooled>10000&&fallback>1000);else check(!pooled);
 Cmd invalid{Cmd::BindVertexAttribs};invalid.n=1;invalid.a[3]=experimental_layout::command_tag;invalid.a[4]=UINT64_MAX;
 bool caught=false;try{replay_candidate(s,invalid,*c.recording);}catch(const std::runtime_error&){caught=true;}check(caught==bool(experimental_layout::mode()));
 std::printf("PASS %u actual record/replay events, %u pooled, %u fallback; original byte arrays, list reuse, inherited/copied state, zero counts, capacity and corrupted-handle/blob checks\n",events,pooled,fallback);
}
'''
for key,value in [('CANDIDATE_RECORD',candidate_record),('REFERENCE_RECORD',reference_record),('CANDIDATE_REPLAY',candidate_replay),('REFERENCE_REPLAY',reference_replay)]:test=test.replace(key,value)
source=out/'check.cpp';source.write_text(test,encoding='utf-8')
m=json.loads((r/'Source/build-manifest.json').read_text(encoding='utf-8'));u=next(u for u in m['units']if u['id']==175);includes=[v for v in u['command']if v.startswith('-I')]
exe=out/'check.exe';subprocess.run([m['linker'],'-std=c++20','-O2','-march=x86-64-v3','-fms-runtime-lib=static','-D_CRT_SECURE_NO_WARNINGS','-DNOMINMAX','-I'+str(r/'Source/native-renderer'),*includes,'-ivfsoverlay',str(r/'Source/native-renderer/selected-vfs.json'),str(source),'-o',str(exe)],cwd=r,check=True)
for mode in ('0','1','2'):
 print('ACTUAL LAYOUT MODE',mode,flush=True);subprocess.run([str(exe)],cwd=r,env={**os.environ,'CATHERINE_NATIVE_LAYOUT_POOL':mode,'CATHERINE_NATIVE_REPLAY_LAYOUT':'0'},check=True,timeout=120)
