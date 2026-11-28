"""Exact command expansion and actual original/candidate binding effects."""
from pathlib import Path
import argparse,json,os,subprocess
p=argparse.ArgumentParser();p.add_argument('--linux',action='store_true');a=p.parse_args()
r=Path(__file__).resolve().parents[2];out=r/'Build/small-bindings-check';out.mkdir(exist_ok=True)
s=(r/'Source/native-renderer/nvn_draw_state_native_layout_memo.cpp').read_text()
candidate=s[s.index('void draw_small_binding_packet('):s.index('void draw_command(')]
reference=(r/'Source/tests/native-renderer/small_bindings_reference.inc').read_text()
test=r'''
#include "native_small_bindings.h"
#include "root9_native_api.h"
#include "c03_native_api.h"
#include <array>
#include <stdexcept>
#include <string>
#include <random>
#include <algorithm>
namespace nx {void log(const char*,...){} [[noreturn]]void fatal(const char* s,...){throw std::runtime_error(s);}}
using namespace nx;using namespace nx::nvn;
constexpr int kStages=6;
constexpr uint32_t root9_uniform_magic=0x52394333u,c03_uniform_magic=0x43303352u;
struct Range{uint64_t address=0,size=0;};
struct State{Range uniforms[kStages][18]{},vertex_buffers[16]{};uint64_t textures[kStages][32]{};}g_state;
struct Effect{unsigned kind;int stage,slot;uint64_t address,size;uint32_t mask;std::vector<uint8_t> bytes;bool present;bool operator==(const Effect&)const=default;};
std::vector<Effect> effects;
void root9_apply_uniform(int stage,int slot,uint64_t address,uint64_t size,const uint8_t* blob){effects.push_back({0,stage,slot,address,size,0,blob?std::vector<uint8_t>(blob,blob+sizeof(catherine::root9::RigidPacket)):std::vector<uint8_t>{},blob!=nullptr});}
namespace c02_uniform_provenance{void apply(int stage,int slot,uint64_t address,uint64_t size,uint32_t mask){effects.push_back({1,stage,slot,address,size,mask,{},false});}}
void c03_apply_uniform(int stage,int slot,uint64_t address,uint64_t size,const uint8_t* blob){effects.push_back({2,stage,slot,address,size,0,blob?std::vector<uint8_t>(blob,blob+sizeof(CatherineC03RigidPacket)):std::vector<uint8_t>{},blob!=nullptr});}
CANDIDATE
void original(const Cmd& c,const CmdList& list){
 auto& s=g_state;
 auto blob=[&](size_t size)->const uint8_t*{return c.blob<list.blobs.size()&&list.blobs[c.blob].size()>=size?list.blobs[c.blob].data():nullptr;};
 switch(c.op){REFERENCE default:break;}
}
void check(bool b){if(!b)throw std::runtime_error("small binding assertion");}
std::vector<Cmd> expand(const CmdList& list){
 std::vector<Cmd> out;
 for(const auto& c:list.cmds){if(c.op==Cmd::BindSmallPacket){check(small_bindings::valid(c));for(unsigned i=0;i<c.n;++i)out.push_back(small_bindings::expand(c,i));}else out.push_back(c);}
 return out;
}
void play(const CmdList& list,bool packet){for(const auto& c:list.cmds){if(c.op==Cmd::BindSmallPacket&&packet)draw_small_binding_packet(c,list);else if(c.op==Cmd::BindSmallPacket){for(unsigned j=0;j<c.n;++j)original(small_bindings::expand(c,j),list);}else original(c,list);}}
int main(){
 std::mt19937_64 random(0x374723);
 uint64_t events=0,packets=0;
 for(int mode=0;mode<=2;++mode)for(unsigned round=0;round<120;++round){
  CmdList old,candidate;
  for(size_t n:{size_t(0),size_t(1),sizeof(catherine::root9::RigidPacket)-1,sizeof(catherine::root9::RigidPacket),sizeof(catherine::root9::RigidPacket)+1,sizeof(CatherineC03RigidPacket),sizeof(CatherineC03RigidPacket)+1}){
   std::vector<uint8_t> v(n);for(auto& b:v)b=uint8_t(random());old.blobs.emplace_back(v.begin(),v.end());candidate.blobs.emplace_back(v.begin(),v.end());
  }
  for(unsigned n=0;n<800;++n){
   ++events;Cmd c{Cmd::Op(n%7==0?unsigned(Cmd::DrawElements):unsigned(Cmd::BindUniformBuffer))};
   if(n%7)c.op=std::array{Cmd::BindUniformBuffer,Cmd::BindTexture,Cmd::BindVertexBuffer}[random()%3];
   c.a[0]=random();c.a[1]=random()%1000;c.blob=uint32_t(random()%11);
   c.i[0]=int(random()%10)-2;c.i[1]=int(random()%38)-3;
   c.mask=std::array<uint32_t,4>{0,root9_uniform_magic,c03_uniform_magic,0x12345}[random()%4];
   // Unknown payloads/debug fields must remain ordinary commands, byte exact.
   if(n%31==0)c.a[7]=0x445566778899aabbull;
   if(n%37==0)c.a[8]=random();
   if(n%41==0)c.n=1;
   if(n%47==0)c.i[3]=13;
   if(n%53==0)std::memcpy(c.f,&c.a[0],sizeof c.a[0]);
   old.cmds.push_back(c);
   if(!small_bindings::append(candidate.cmds,candidate.small_binding_oracle,c,mode))candidate.cmds.push_back(c);
   const auto current=expand(candidate);check(current.size()==old.cmds.size());check(small_bindings::logical_count(candidate.cmds)==old.cmds.size());
   for(size_t j=0;j<current.size();++j)check(small_bindings::same(current[j],old.cmds[j]));
   if(n%79==0){
    // Inherited lists and repeated replays retain caller state and blob ownership.
    State initial{};initial.textures[0][0]=random();g_state=initial;effects.clear();play(old,false);const auto expected=g_state;const auto tape=effects;
    g_state=initial;effects.clear();play(candidate,true);check(!std::memcmp(&g_state,&expected,sizeof g_state)&&effects==tape);
   }
  }
  for(const auto& c:candidate.cmds)packets+=c.op==Cmd::BindSmallPacket;
  auto copy=candidate;candidate.cmds.clear();candidate.small_binding_oracle.clear();
  State initial{};initial.vertex_buffers[3]={123,456};g_state=initial;effects.clear();play(old,false);const auto expected=g_state;const auto tape=effects;
  g_state=initial;effects.clear();play(copy,true);play(copy,true);const auto doubled=effects;
  g_state=initial;effects.clear();play(old,false);play(old,false);check(!std::memcmp(&g_state,&expected,sizeof g_state)&&effects==doubled);
  // Packet validation must reject modified original source or invalid metadata.
  if(mode==2)for(auto& c:copy.cmds)if(c.op==Cmd::BindSmallPacket){
   auto saved=c;auto bad=[&]{bool failed=false;try{draw_small_binding_packet(c,copy);}catch(const std::runtime_error&){failed=true;}check(failed);c=saved;};
   c.n=4;bad();c.blob=UINT32_MAX;bad();c.mask=0;bad();small_bindings::payload(c)[96]=uint8_t(Cmd::CallList);bad();
   small_bindings::payload(c)[0]^=1;bad();copy.small_binding_oracle[c.blob].a[0]^=1;bad();break;
  }
 }
 check(packets>20000);
 std::printf("PASS %llu mixed original commands, %llu compact packets: full fields/order, invalid fallback, original replay state and ordered provenance/blob bytes, inheritance/reuse and corruption\n",(unsigned long long)events,(unsigned long long)packets);
}
'''.replace('CANDIDATE',candidate).replace('REFERENCE',reference)
source=out/'check.cpp';source.write_text(test,encoding='utf-8')
m=json.loads((r/'Source/build-manifest.json').read_text());u=next(u for u in m['units']if u['id']==173)
includes=[v for v in u['command']if v.startswith('-I')]
for h in ['Source/imports/timing-audit/frame-advance-audit-2026-11-20/root9-index-release178-vfs-1795273636446245000','Source/imports/timing-audit/frame-advance-audit-2026-11-20/c03-private-host-units-1795315441832896200/include']:includes.insert(0,'-I'+str(r/h))
if a.linux:
 includes=[v.replace('C:/','/mnt/c/').replace('\\','/')for v in includes]
 cmd=['clang++','-std=c++20','-O2','-march=x86-64-v3','-I'+str(r/'Build/launcher-linux-syntax/include'),'-I'+str(r/'Source/native-renderer'),*includes,str(source),'-o',str(out/'check-linux')]
else:
 cmd=[m['linker'],'-std=c++20','-O2','-march=x86-64-v3','-fms-runtime-lib=static','-D_CRT_SECURE_NO_WARNINGS','-DNOMINMAX','-I'+str(r/'Source/native-renderer'),*includes,'-ivfsoverlay',str(r/'Source/native-renderer/selected-vfs.json'),str(source),'-o',str(out/'check.exe')]
subprocess.run(cmd,cwd=r,check=True)
subprocess.run([str(out/('check-linux'if a.linux else'check.exe'))],cwd=r,check=True,timeout=120)
