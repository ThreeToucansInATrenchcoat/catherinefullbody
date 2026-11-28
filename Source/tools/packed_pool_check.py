"""Actual packed emitter and canonical raw memo versus original byte decoders."""
from pathlib import Path
import json,os,subprocess
r=Path(__file__).resolve().parents[2];out=r/'Build/packed-pool-check';out.mkdir(exist_ok=True)
s=(r/'Source/native-renderer/nvn_state_native_packed.cpp').read_text(encoding='utf-8');a=s.index('extern "C" void catherine_engine_emit_packed_layout(');b=s.index('\nextern "C" void catherine_engine_emit_attributes(',a);candidate=s[a:b]
reference=(r/'Source/tests/native-renderer/layout_packed_reference.inc').read_text(encoding='utf-8');raw=(r/'Source/tests/native-renderer/layout_raw_reference.inc').read_text(encoding='utf-8')
test=r'''
#include "nvn.h"
#include "engine_native_layouts.h"
#include "native_packed_pool.h"
#include "native_layout_memo.h"
#include <random>
#include <stdexcept>
#include <cstdio>
namespace nx {void log(const char*,...){} [[noreturn]]void fatal(const char* what,...){throw std::runtime_error(what);}}
using namespace nx;using namespace nx::nvn;
namespace experimental_record { RAW_REFERENCE }
struct Output {Cmd command{Cmd::BindVertexAttribs};std::vector<uint8_t> bytes;};
Output* output=nullptr;
bool learning=false;experimental_record::PackedLayoutMemo learned;uint64_t revision=1;unsigned record_calls=0;uint32_t* mutate_source=nullptr;
namespace nx::nvn {void record(uint64_t,Cmd c,const void* p,size_t size){output->command=c;output->bytes.assign(static_cast<const uint8_t*>(p),static_cast<const uint8_t*>(p)+size);++record_calls;++revision;if(mutate_source)mutate_source[0]^=128;}}
extern "C" int catherine_native_packed_layout_skip(uint64_t,unsigned kind,uint32_t count,const void* p){return learning&&learned.matches(kind,count,p,revision);}
extern "C" void catherine_native_packed_layout_learn(uint64_t,unsigned kind,uint32_t count,const void* p){if(learning)learned.learn(kind,count,p,revision);}
CANDIDATE_EMITTER
REFERENCE_EMITTER
void check_at(bool ok,int line){if(!ok){std::fprintf(stderr,"FAIL packed pool line %d\n",line);std::abort();}}
#define check(value) check_at((value),__LINE__)
int main(){
 VertexAttrib permanent_zero[32]{};const auto* zero_row=experimental_layout::pool<VertexAttrib>().intern(32,permanent_zero);check(zero_row);
 std::mt19937_64 random(0x33a10906);
 experimental_record::RawLayoutMemo<Cmd> current;
 experimental_record::ReferenceRawLayoutMemo<Cmd> original;
 unsigned fast=0,duplicates=0;
 for(unsigned n=0;n<100000;++n){
  Cmd c{n%2?Cmd::BindVertexStreams:Cmd::BindVertexAttribs};c.n=1+(n<50000?(n/8)%16:random()%16);
  VertexAttrib attrs[32]{};VertexStream streams[32]{};unsigned key=n<50000?(n/8)%23:random()%23;
  for(unsigned k=0;k<c.n;++k){attrs[k]={key,k*12,key%3};streams[k]={key*4+8,k%2};}
  const size_t stride=c.op==Cmd::BindVertexAttribs?sizeof(VertexAttrib):sizeof(VertexStream),bytes=size_t(c.n)*stride;
  const void* data=c.op==Cmd::BindVertexAttribs?static_cast<const void*>(attrs):static_cast<const void*>(streams);
  const void* identity=nullptr;
  if(n%3){
   if(c.op==Cmd::BindVertexAttribs){auto* row=experimental_layout::pool<VertexAttrib>().intern(c.n,data);if(row){identity=row;data=row->values.data();}}
   else {auto* row=experimental_layout::pool<VertexStream>().intern(c.n,data);if(row){identity=row;data=row->values.data();}}
  }
  if(n%17==0)c.op=Cmd::CallList;
  if(n%31==0)c.a[6]=1;
  if(n%43==0)c.a[7]=1;
  bool enabled=n%47!=0;
  bool expected=original.observe(c,data,bytes,stride,enabled);
  bool actual=identity?current.observe_immutable(c,data,bytes,stride,enabled,identity):current.observe(c,data,bytes,stride,enabled);
  fast+=identity!=nullptr;
  duplicates+=actual;
  check(actual==expected&&current.revision(0)==original.revision(0)&&current.revision(1)==original.revision(1));
  attrs[0].offset^=0xabcd;streams[0].stride^=0x1234;
 }
 check(fast>50000&&duplicates>5000);
 // Exact per-callback snapshots, A/B/A, all counts, unaligned keys and unused
 // packed bits. The original emitter remains an independent decoder oracle.
 for(unsigned n=0;n<30000;++n){
  unsigned seed=n<15000?n%31:n;
  alignas(16) uint8_t storage[260]{};auto* packed=storage+(n%4);unsigned kind=seed%2,count=seed%33;
  for(unsigned k=0;k<32;++k){uint64_t bits=(uint64_t((seed%19)+k*31)<<11)^(seed%7);std::memcpy(packed+8*k,&bits,8);}
  Output a,b;output=&a;catherine_engine_emit_packed_layout(1,kind,count,packed,0);
  output=&b;catherine_reference_emit_packed_layout(1,kind,count,packed,0);
  check(a.command.op==b.command.op&&a.command.n==b.command.n&&a.command.mask==b.command.mask&&a.bytes==b.bytes);
  if(a.command.a[3]==experimental_layout::command_tag){
   if(!kind){auto* row=experimental_layout::pool<VertexAttrib>().resolve(a.command.a[4],count);check(row&&!std::memcmp(row->values.data(),a.bytes.data(),a.bytes.size()));}
   else {auto* row=experimental_layout::pool<VertexStream>().resolve(a.command.a[4],count);check(row&&!std::memcmp(row->values.data(),a.bytes.data(),a.bytes.size()));}
  }
  packed[0]^=0xff;
 }
 experimental_layout::PackedFront<VertexAttrib,4> cache;
 uint32_t packed[32]{};VertexAttrib decoded[32]{};
 auto* row=zero_row;cache.learn(32,packed,row);packed[4]=123;
 uint32_t old[32]{};check(cache.find(32,old)==row&&cache.find(32,packed)==nullptr&&!cache.find(0,old)&&!cache.find(33,old)&&!cache.find(1,nullptr));
 for(unsigned kind=2;kind<4;++kind){Output a;output=&a;bool caught=false;try{catherine_engine_emit_packed_layout(1,kind,1,packed,0);}catch(const std::runtime_error&){caught=true;}check(caught);}
 // Deterministic saturated-pool counterexample: the source changes after the
 // callback has recorded K0 but before duplicate learning. The next K1 setter
 // must still record; the original guest-pointer learn incorrectly skips it.
 for(unsigned n=0;n<5000;++n){VertexAttrib fill[3]{{777,n,31},{3,64,1},{4,16,2}};experimental_layout::pool<VertexAttrib>().intern(3,fill);}
 uint32_t key0[3]{(1001u<<21)|(12345u<<7)|11u,(998u<<21)|(321u<<7)|13u,(999u<<21)|(543u<<7)|7u};
 VertexAttrib expected_key[3];for(unsigned n=0;n<3;++n)expected_key[n]={(key0[n]>>21)&1023,(key0[n]>>7)&16383,key0[n]&31};
 check(!experimental_layout::pool<VertexAttrib>().intern(3,expected_key));
 uint32_t mutable_key[3];std::memcpy(mutable_key,key0,sizeof key0);learned={};learning=true;revision=1;record_calls=0;mutate_source=mutable_key;Output emitted;output=&emitted;
 catherine_engine_emit_packed_layout(1,0,3,mutable_key,0);check(record_calls==1&&mutable_key[0]!=key0[0]);mutate_source=nullptr;
 catherine_engine_emit_packed_layout(1,0,3,mutable_key,0);check(record_calls==2);
 std::memcpy(mutable_key,key0,sizeof key0);learned={};revision=1;record_calls=0;mutate_source=mutable_key;
 catherine_reference_emit_packed_layout(1,0,3,mutable_key,0);check(record_calls==1);mutate_source=nullptr;
 catherine_reference_emit_packed_layout(1,0,3,mutable_key,0);check(record_calls==1);learning=false;
 std::puts("PASS 100000 actual old/new raw memo events and 30000 original packed decoder callbacks; immutable/generic changes, revisions, barriers, counts, unaligned snapshot keys and mutations");
}
'''
for key,value in [('RAW_REFERENCE',raw),('CANDIDATE_EMITTER',candidate),('REFERENCE_EMITTER',reference)]:test=test.replace(key,value)
source=out/'check.cpp';source.write_text(test,encoding='utf-8')
m=json.loads((r/'Source/build-manifest.json').read_text(encoding='utf-8'));u=next(u for u in m['units']if u['id']==203);includes=[v for v in u['command']if v.startswith('-I')]
exe=out/'check.exe';subprocess.run([m['linker'],'-std=c++20','-O2','-march=x86-64-v3','-fms-runtime-lib=static','-D_CRT_SECURE_NO_WARNINGS','-DNOMINMAX','-I'+str(r/'Source/native-renderer'),*includes,'-ivfsoverlay',str(r/'Source/native-renderer/selected-vfs.json'),str(source),'-o',str(exe)],cwd=r,check=True)
for mode in ('0','1','2'):
 print('PACKED POOL MODE',mode,flush=True);subprocess.run([str(exe)],cwd=r,env={**os.environ,'CATHERINE_NATIVE_LAYOUT_POOL':'2'if mode=='2'else '1','CATHERINE_NATIVE_PACKED_POOL':mode},check=True,timeout=120)
