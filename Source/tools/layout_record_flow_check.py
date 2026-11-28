"""Compare actual pre/blob/late record bodies including physical command omission."""
from pathlib import Path
import json,os,subprocess
r=Path(__file__).resolve().parents[2];out=r/'Build/layout-record-flow';out.mkdir(exist_ok=True)
s=(r/'Source/native-renderer/nvn_cmd_native_targets.cpp').read_text(encoding='utf-8')
a=s.index('    // Native simple bindings:');b=s.index('    if (cmd.op == Cmd::CopyBufferToTexture)',a);pre=s[a:b]
a=s.index('    authenticate_layout_row(); // Attachments');b=s.index('    if(dedup){',a);middle=s[a:b]
a=b;b=s.index('    cb->recording->cmds.push_back(cmd);',a)+len('    cb->recording->cmds.push_back(cmd);');late=s[a:b]
fixtures=r/'Source/tests/native-renderer'
refpre=(fixtures/'layout_record_pre_reference.inc').read_text(encoding='utf-8');refmiddle=(fixtures/'layout_record_reference.inc').read_text(encoding='utf-8');reflate=(fixtures/'layout_record_late_reference.inc').read_text(encoding='utf-8');raw=(fixtures/'layout_raw_reference.inc').read_text(encoding='utf-8')
test=r'''
#include "nvn.h"
#include "native_packed_pool.h"
#include "native_layout_memo.h"
#include "native_small_bindings.h"
#include <cstdio>
#include <stdexcept>
namespace nx {void log(const char*,...){} [[noreturn]]void fatal(const char* what,...){throw std::runtime_error(what);}}
using namespace nx;using namespace nx::nvn;
namespace experimental_record { RAW_REFERENCE }
int g_dedup=0,g_routing=0,g_early=0,g_attach=0,g_account=0;
bool record_accounting(){return g_account;}
int layout_dedup_mode(){return g_dedup;}int record_routing_mode(){return g_routing;}bool early_layout_on(){return g_early!=0;}
namespace nx::nvn::producer_pipeline {int mode(){return g_attach==2;}}
struct Proof {void* state=nullptr;uint64_t guest=0,revision=0;unsigned kind=0;};
struct OriginalList {std::vector<Cmd> cmds;std::vector<DeferredCapture> deferred_captures;std::vector<std::vector<uint8_t>> blobs;};
template<class List,class Raw>struct Buffer {std::shared_ptr<List> recording=std::make_shared<List>();uint64_t blob_count=0;const List* memo93_list=nullptr;uint32_t memo93[64]{};experimental_record::LayoutMemo<Cmd> layouts;Raw raw_layouts;Buffer(){std::fill(std::begin(memo93),std::end(memo93),UINT32_MAX);}};
using CandidateBuffer=Buffer<CmdList,experimental_record::RawLayoutMemo<Cmd>>;
using ReferenceBuffer=Buffer<OriginalList,experimental_record::ReferenceRawLayoutMemo<Cmd>>;
void attach_fixture(Cmd& c,const void*& blob,size_t& size,std::vector<uint8_t>& scratch){
 if(!g_attach||!blob||!size||(c.op!=Cmd::BindVertexAttribs&&c.op!=Cmd::BindVertexStreams))return;
 size_t prefix=size;scratch.resize(size+(g_attach==2?8:0));std::memcpy(scratch.data(),blob,size);
 if(g_attach==2){c.a[5]=prefix;c.a[6]=0x123456789ull;std::memset(scratch.data()+prefix,0xa5,8);}
 blob=scratch.data();size=scratch.size();
}
void candidate(CandidateBuffer* cb,Cmd cmd,const void* blob,size_t size){
 uint64_t guest=1;Proof packed_candidate{},last_packed_record{};if(g_account)cb->layouts.count_record();
 CANDIDATE_PRE
 std::vector<uint8_t> scratch;attach_fixture(cmd,blob,size,scratch);
 CANDIDATE_MIDDLE
 CANDIDATE_LATE
}
std::vector<Cmd> expanded(const CandidateBuffer& cb){std::vector<Cmd> out;for(const auto& c:cb.recording->cmds){if(c.op==Cmd::BindSmallPacket){if(!small_bindings::valid(c))throw std::runtime_error("invalid binding packet");for(unsigned j=0;j<c.n;++j)out.push_back(small_bindings::expand(c,j));}else out.push_back(c);}return out;}
void reference(ReferenceBuffer* cb,Cmd cmd,const void* blob,size_t size){
 uint64_t guest=1;Proof packed_candidate{},last_packed_record{};if(g_account)cb->layouts.count_record();
 REFERENCE_PRE
 std::vector<uint8_t> scratch;attach_fixture(cmd,blob,size,scratch);
 REFERENCE_MIDDLE
 REFERENCE_LATE
}
static unsigned event_number=0;
void check_at(bool ok,int line){if(!ok){std::fprintf(stderr,"FAIL flow line %d event %u dedup %d routing %d early %d attach %d account %d\n",line,event_number,g_dedup,g_routing,g_early,g_attach,g_account);std::abort();}}
#define check(value) check_at((value),__LINE__)
void same_cmd(const Cmd& a,const Cmd& b){
 check(a.op==b.op&&a.n==b.n&&a.mask==b.mask&&a.blob==b.blob&&!std::memcmp(a.f,b.f,sizeof a.f)&&!std::memcmp(a.i,b.i,sizeof a.i));
 bool layout=a.op==Cmd::BindVertexAttribs||a.op==Cmd::BindVertexStreams;
 for(unsigned n=0;n<9;++n)if(!(experimental_layout::mode()&&layout&&(n==3||n==4)))check(a.a[n]==b.a[n]);
}
int main(){
 unsigned configs=0;
 for(g_dedup=0;g_dedup<3;++g_dedup)for(g_routing=0;g_routing<3;++g_routing)for(g_early=0;g_early<2;++g_early)for(g_attach=0;g_attach<3;++g_attach)for(g_account=0;g_account<2;++g_account){
  CandidateBuffer c;ReferenceBuffer r;++configs;
  for(unsigned round=0;round<3;++round){
   c.blob_count=r.blob_count=0;c.recording->cmds.clear();r.recording->cmds.clear();c.recording->deferred_captures.clear();r.recording->deferred_captures.clear();c.layouts.reset();r.layouts.reset();c.raw_layouts.invalidate();r.raw_layouts.invalidate();
   for(unsigned n=0;n<240;++n){
    ++event_number;
    Cmd input{(n/7)%2?Cmd::BindVertexStreams:Cmd::BindVertexAttribs};input.n=(n/3)%9;
    if(n%37==0){input.op=Cmd::CallList;input.a[0]=0x1000+n;input.a[3]=experimental_layout::command_tag;input.a[4]=17;}
    if(n%43==0)input.a[7]=7;
    VertexAttrib attrs[32]{};VertexStream streams[32]{};
    for(unsigned k=0;k<32;++k){attrs[k]={1+(n/9)%5,k*12,(n/9)%3};streams[k]={16+4*((n/9)%5),k%2};}
    if(n%12<4){input=Cmd{n%12==0?Cmd::BindVertexBuffer:n%12==1?Cmd::BindTexture:Cmd::BindUniformBuffer};input.i[0]=n%6;input.i[1]=n%18;input.a[0]=n*128;input.a[1]=64;}
    bool attr=input.op==Cmd::BindVertexAttribs,layout=attr||input.op==Cmd::BindVertexStreams;
    const void* bytes=layout?(attr?static_cast<const void*>(attrs):static_cast<const void*>(streams)):nullptr;
    size_t size=layout?size_t(input.n)*(attr?sizeof(VertexAttrib):sizeof(VertexStream)):0;
    Cmd actual=input;
    const void* canonical=nullptr;uint32_t row_id=0;
    if(layout&&input.n){
     if(attr){if(auto* row=experimental_layout::pool<VertexAttrib>().intern(input.n,bytes)){canonical=row->values.data();row_id=row->id;}}
     else {if(auto* row=experimental_layout::pool<VertexStream>().intern(input.n,bytes)){canonical=row->values.data();row_id=row->id;}}
    }
    const void* actual_bytes=bytes;
    if(layout&&row_id&&n%3==0&&experimental_layout::mode()){actual.a[3]=experimental_layout::command_tag;actual.a[4]=row_id;actual_bytes=canonical;}
    else if(layout&&n%13==0){input.a[3]=actual.a[3]=experimental_layout::command_tag;input.a[4]=actual.a[4]=row_id?row_id:UINT64_MAX;}
    candidate(&c,actual,actual_bytes,size);reference(&r,input,bytes,size);
    const auto commands=expanded(c);
    check(c.blob_count==r.blob_count&&c.layouts.logical_commands==r.layouts.logical_commands&&commands.size()==r.recording->cmds.size());
    check(c.raw_layouts.revision(0)==r.raw_layouts.revision(0)&&c.raw_layouts.revision(1)==r.raw_layouts.revision(1));
    if(!commands.empty())same_cmd(commands.back(),r.recording->cmds.back());
   }
   const auto commands=expanded(c);for(size_t n=0;n<commands.size();++n)same_cmd(commands[n],r.recording->cmds[n]);
   check(c.recording->deferred_captures.size()==r.recording->deferred_captures.size());
   for(size_t n=0;n<c.recording->deferred_captures.size();++n){const auto& a=c.recording->deferred_captures[n];const auto& b=r.recording->deferred_captures[n];check(a.op==b.op&&a.count==b.count&&a.kind==b.kind&&a.address==b.address);}
   for(size_t n=0;n<c.blob_count;++n){const auto& a=c.recording->blobs[n];const auto& b=r.recording->blobs[n];check(a.size()==b.size()&&bool(a.data())==bool(b.data())&&(b.empty()||!std::memcmp(a.data(),b.data(),b.size())));}
   check((g_account?c.layouts.logical_commands:c.recording->cmds.size())*sizeof(Cmd)==(g_account?r.layouts.logical_commands:r.recording->cmds.size())*sizeof(Cmd));
  }
 }
 std::printf("PASS %u full record-flow events / %u configurations: physical command order, late/raw duplicate omission, debug markers, logical memory, blob reuse, generic/direct rows, attachment fallback and non-layout magic payload\n",event_number,configs);
}
'''
for key,value in [('RAW_REFERENCE',raw),('CANDIDATE_PRE',pre),('CANDIDATE_MIDDLE',middle),('CANDIDATE_LATE',late),('REFERENCE_PRE',refpre),('REFERENCE_MIDDLE',refmiddle),('REFERENCE_LATE',reflate)]:test=test.replace(key,value)
source=out/'check.cpp';source.write_text(test,encoding='utf-8')
m=json.loads((r/'Source/build-manifest.json').read_text(encoding='utf-8'));u=next(u for u in m['units']if u['id']==168);includes=[v for v in u['command']if v.startswith('-I')]
exe=out/'check.exe';subprocess.run([m['linker'],'-std=c++20','-O2','-march=x86-64-v3','-fms-runtime-lib=static','-D_CRT_SECURE_NO_WARNINGS','-DNOMINMAX','-I'+str(r/'Source/native-renderer'),*includes,'-ivfsoverlay',str(r/'Source/native-renderer/selected-vfs.json'),str(source),'-o',str(exe)],cwd=r,check=True)
for pool,identities,compact,recording in [('0','0','0','0'),('0','0','0','1'),('0','0','1','0'),('0','0','1','1'),('0','0','2','2'),('0','1','1','1'),('1','0','1','1'),('1','1','1','1'),('1','2','2','2'),('2','2','2','2')]:
 print('FLOW MODES',pool,identities,flush=True);subprocess.run([str(exe)],cwd=r,env={**os.environ,'CATHERINE_NATIVE_LAYOUT_POOL':pool,'CATHERINE_NATIVE_LAYOUT_IDENTITIES':identities,'CATHERINE_NATIVE_SMALL_BINDINGS':compact,'CATHERINE_NATIVE_BINDING_RECORD':recording},check=True,timeout=120)
