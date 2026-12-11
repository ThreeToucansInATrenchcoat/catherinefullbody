"""Exercise the actual title-entry fade gate and its unchanged native call prefix."""
from pathlib import Path
import hashlib,json,os,subprocess
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Build/native-motion/title-movie-return-test'
OUT.mkdir(parents=True,exist_ok=True)
manifest=json.loads((ROOT/'Source/build-manifest.json').read_text())
units=[u for u in manifest['units']if str(u['source']).replace('\\','/').endswith('/main19-icon-babel-mouse.c')]
assert len(units)==1
source=Path(units[0]['source'])
if not source.is_file():source=ROOT/('Source/'+str(source).replace('\\','/').split('/Source/',1)[1])
text=source.read_text()
entry=text.split('void f_700028ff40(Cpu *c) {',1)[1].split('\nvoid f_70002907f0(',1)[0]
end=entry.index('L_7000290700:;')
start=entry.rindex('    { uint64_t ea = c->x[26] + 0x0ull;',0,end)
body=entry[start:end+len('L_7000290700:;')]
gate='if (fc_add32(&F, CC_EQ) && !return_from_movie) { goto L_7000290700; }'
assert body.count(gate)==1 and body.count('f_700008c790(c);')==1
assert 'c->v[0] = 0x3f400000ull;'in body and 'x1 = (uint32_t)(0u | 0u);'in body
assert body.count('ST')==0
# The oracle keeps the actual native prefix and forces its call only for the
# intended new case; all ordinary cases use the original native gate.
native=body.replace(gate,'if (fc_add32(&F, CC_EQ)) { goto L_7000290700; }')
forced=body.replace(gate,'if (0) { goto L_7000290700; }')
fixture=r"""
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
#define CHECK(c) do{if(!(c)){std::fprintf(stderr,"check failed line %d: %s\n",__LINE__,#c);std::exit(42);}}while(0)
struct Cpu{std::array<uint64_t,32>x{},v{};bool operator==(const Cpu&)const=default;};
struct Flags{bool eq=false;};enum{CC_EQ=0};
struct Call{uint64_t owner,direction,seconds,return_pc;bool operator==(const Call&)const=default;};
static uint16_t selection;static std::vector<Call>calls;static std::vector<uint64_t>reads;
static uint16_t LD16(uint64_t a){CHECK(a==0x2000);reads.push_back(a);return selection;}
static uint64_t LD64(uint64_t a){CHECK(a==0x3000);reads.push_back(a);return 0x4000;}
static uint32_t fadd32(Flags*f,uint32_t a,uint32_t b){auto r=a+b;f->eq=r==0;return r;}
static bool fc_add32(Flags*f,int cc){CHECK(cc==CC_EQ);return f->eq;}
static void f_700008c790(Cpu*c){calls.push_back({c->x[0],c->x[1],c->v[0],c->x[30]});}
static void actual(Cpu*c,int return_from_movie){Flags F{};uint64_t x0=c->x[0],x1=c->x[1],x2=c->x[2],x8=c->x[8],x30=c->x[30];
/* ACTUAL */
}
static void original_native(Cpu*c,int return_from_movie){Flags F{};uint64_t x0=c->x[0],x1=c->x[1],x2=c->x[2],x8=c->x[8],x30=c->x[30];
/* NATIVE */
}
static void forced_native(Cpu*c,int return_from_movie){Flags F{};uint64_t x0=c->x[0],x1=c->x[1],x2=c->x[2],x8=c->x[8],x30=c->x[30];
/* FORCED */
}
int main(){unsigned cases=0;
 for(unsigned value=0;value<=0xffff;++value)for(int movie:{0,1}){
  selection=value;Cpu before;for(unsigned i=0;i<32;++i){before.x[i]=0xa500+i;before.v[i]=0x5a00+i;}before.x[25]=0x3000;before.x[26]=0x2000;
  auto a=before;calls.clear();reads.clear();actual(&a,movie);const auto actual_calls=calls;const auto actual_reads=reads;
  auto expected=before;calls.clear();reads.clear();if(value==0xffff&&movie)forced_native(&expected,movie);else original_native(&expected,movie);
  CHECK(a==expected);CHECK(actual_calls==calls);CHECK(actual_reads==reads);
  const bool should_call=value!=0xffff||movie;CHECK(actual_calls.size()==unsigned(should_call));
  if(should_call){const Call authored{0x4000,0,0x3f400000,0x7000290700};CHECK(actual_calls[0]==authored);}
  ++cases;
 }
 std::printf("{\"passed\":true,\"cases\":%u,\"original_native_prefix_preserved\":true,\"only_movie_ffff_adds_reveal\":true}\n",cases);
}
"""
def make(actual):return fixture.replace('/* ACTUAL */',actual).replace('/* NATIVE */',native).replace('/* FORCED */',forced)
compiler=manifest['compiler']if os.name=='nt'else os.environ.get('CXX','clang++')
def run(name,actual,success):
 cpp=OUT/(name+'.cpp');exe=OUT/(name+('.exe'if os.name=='nt'else''));cpp.write_text(make(actual))
 c=subprocess.run([compiler,'-std=c++20','-O2',str(cpp),'-o',str(exe)],capture_output=True,text=True);(OUT/(name+'-compile.log')).write_text(c.stdout+c.stderr);assert c.returncode==0,c.stderr[-3000:]
 r=subprocess.run([str(exe)],capture_output=True,text=True);(OUT/(name+'-run.log')).write_text(r.stdout+r.stderr);assert(r.returncode==0)==success,(name,r.returncode,r.stdout,r.stderr);return r
accepted=json.loads(run('accepted',body,True).stdout)
mutants={'missing_movie_reveal':body.replace(' && !return_from_movie',''),'inverted_movie_guard':body.replace('!return_from_movie','return_from_movie'),'always_reveal':body.replace(gate,'if (0) { goto L_7000290700; }'),'wrong_duration':body.replace('0x3f400000ull','0x3f800000ull'),'wrong_fader_owner':body.replace('c->x[25] + 0x0ull','c->x[26] + 0x0ull')}
negative=[]
for name,b in mutants.items():
 assert b!=body;r=run(name,b,False);negative.append(dict(name=name,rejected=True,exit_code=r.returncode))
report=dict(passed=True,accepted=accepted,negative_controls=negative,source=str(source.resolve().relative_to(ROOT)),source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),scope='Compile the actual production title fade gate and native call prefix. Exhaust all 16-bit selections and both movie-return flags, comparing guest-read/call ledger and caller Cpu with original or forced native prefix. No GPU claim.')
(OUT/'result.json').write_text(json.dumps(report,indent=2));print(json.dumps(report,indent=2))
