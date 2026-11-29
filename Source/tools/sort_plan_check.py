"""Compare complete guest recursive sort, stack writes and FP state."""
from pathlib import Path
import json,subprocess,os
r=Path(__file__).resolve().parents[2];e=r/'Build/experiments/native-night-20261127'
def function(s):
 start=s.index('void f_700032a2e0(Cpu *c) {');return s[start:s.index('\nvoid f_',start+5)]
old=function((e/'main23-before-sort.c').read_text()).replace('f_700032a2e0','original_sort')
current=(r/'Source/native-renderer/main23_native_producer.c').read_text()
start=current.index('static __attribute__((noinline)) void native_sort_body')
new=current[start:current.index('void f_700032a2e0(Cpu *c) {',start)]+function(current)
# The same Linux region-query implementation used by the actual runtime.
s=(r/'Source/platform/guest_host_linux.inc').read_text();start=s.index('size_t VirtualQuery(');pos=s.index('{',start);depth=1;i=pos+1
while depth:
 depth+=(s[i]=='{')-(s[i]=='}');i+=1
query=s[start:i]
test=r'''
#include "native_sort_plan.h"
#include <string.h>
#ifndef _WIN32
#include <sys/mman.h>
LINUX_QUERY
#endif
volatile int g_fnprof=0;
void fnprof_hit(uint64_t a,uint64_t b,uint64_t d){abort();}
void rt_udf(Cpu* c,uint64_t pc){abort();}
ORIGINAL
CANDIDATE
#define CHECK(x) do{if(!(x)){fprintf(stderr,"Native sort failed line %d case %u size %u: %s\n",__LINE__,case_number,list_size,#x);abort();}}while(0)
static uint64_t rng=0x917d31b4ca054e3full;
static uint32_t next(void){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return (uint32_t)rng;}
static uint8_t* arena;static uint8_t snapshot[2<<20],expected[2<<20];
static unsigned case_number,list_size;
static void check(unsigned n,unsigned variant){
 list_size=n;++case_number;
 for(unsigned k=0;k<(2<<20);k+=4)memcpy(arena+k,&(uint32_t){next()},4);
 Cpu initial;for(unsigned k=0;k<sizeof initial/4;++k)((uint32_t*)&initial)[k]=next();
 initial.fpcr=(variant&1?FPCR_FZ:0)|(variant&2?FPCR_DN:0)|((uint64_t)(variant%4)<<22);
 initial.sp=(uintptr_t)(arena+(2<<20)-256);initial.x[0]=n?(uintptr_t)(arena+0x10000):0;
 static const uint32_t special[]={0,0x80000000,1,0x80000001,0x00800000,0x80800000,0x7f800000,0xff800000,0x7fc01234,0x7f801234,0x3f800000,0xbf800000};
 for(unsigned i=0;i<n;++i){uint64_t node=(uintptr_t)(arena+0x10000+64*i),key=(uintptr_t)(arena+0xc0000+32*i);ST64(node+48,i+1<n?node+64:0);ST64(node+56,key);uint32_t bits=i%3?next():special[(i+variant)%12];if(variant%5==0)bits=0x3f800000;ST32(key+20,bits);}
 memcpy(snapshot,arena,sizeof snapshot);Cpu reference=initial,candidate=initial;
 _mm_setcsr(0x1f80|(variant%3?0x20:0));rt_fpcr_sync(&reference);original_sort(&reference);const unsigned csr=_mm_getcsr();memcpy(expected,arena,sizeof expected);
 memcpy(arena,snapshot,sizeof snapshot);_mm_setcsr(0x1f80|(variant%3?0x20:0));rt_fpcr_sync(&candidate);f_700032a2e0(&candidate);
 CHECK(_mm_getcsr()==csr);CHECK(!memcmp(&reference,&candidate,sizeof reference));CHECK(!memcmp(arena,expected,sizeof expected));CHECK(native_sort_context.owner_sp==0);
}
int main(){
#ifdef _WIN32
 arena=VirtualAlloc((void*)0x3000000000ull,sizeof snapshot,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
#else
 arena=mmap((void*)0x3000000000ull,sizeof snapshot,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0);if(arena==MAP_FAILED)arena=0;
#endif
 CHECK(arena==(void*)0x3000000000ull);
 static const unsigned sizes[]={0,1,2,3,4,5,7,8,15,16,31,32,33,63,64,65,127,128,129,255,256,257,511,512,513,1023,1024,1025,2047,2048,2049,4095,4096,4097,8191,8192,8193};
 for(unsigned repeat=0;repeat<4;++repeat)for(unsigned n=0;n<sizeof sizes/sizeof *sizes;++n)check(sizes[n],repeat*7+n);
 for(unsigned n=0;n<120;++n)check(next()%1200,n);
 if(native_sort_mode()){
  CHECK(native_sort_plans>100&&native_sort_midpoints>10000);
  // A cycle and an inaccessible link are rejected before mutating any list.
  const uint64_t node=(uintptr_t)arena+0x10000;ST64(node+48,node);NativeSortFrame f=native_sort_enter(node,(uintptr_t)arena+0x1fff00,native_sort_mode());CHECK(!f.enabled&&!native_sort_context.owner_sp);
  f=native_sort_enter(0x3000400000ull,(uintptr_t)arena+0x1fff00,native_sort_mode());CHECK(!f.enabled&&!native_sort_context.owner_sp);
  // Every recursive stack frame is excluded from the node-link fields.
  const uint64_t sp=(uintptr_t)arena+0x1fff00,first=sp-128;
  for(unsigned n=0;n<32;++n){uint64_t a=n?node+64*n:first;ST64(a+48,n==31?0:node+64*(n+1));}
  f=native_sort_enter(first,sp,native_sort_mode());CHECK(!f.enabled&&!native_sort_context.owner_sp);
 }
 if(native_sort_mode()>=3)CHECK(native_sort_queries==0);
 printf("Native sort mode %d: %u complete Cpu/guest-stack/list/FP comparisons, %llu planned nodes, %llu midpoint shortcuts, %llu original-walk checks passed\n",native_sort_mode(),case_number,(unsigned long long)native_sort_nodes,(unsigned long long)native_sort_midpoints,(unsigned long long)native_sort_verified);
}
'''.replace('LINUX_QUERY',query).replace('ORIGINAL',old).replace('CANDIDATE',new)
out=r/'Build/sort-plan-check';out.mkdir(exist_ok=True);p=out/'check.c';p.write_text(test,encoding='utf-8')
m=json.loads((r/'Source/build-manifest.json').read_text());u=next(u for u in m['units']if u['id']==28);includes=[v for v in u['command']if v.startswith('-I')];exe=out/'check.exe'
subprocess.run([m['compiler'],'-fasync-exceptions','-O2','-march=x86-64-v3','-fno-strict-aliasing','-fms-runtime-lib=static','-D_CRT_SECURE_NO_WARNINGS','-I'+str(r/'Source/native-renderer'),*includes,str(p),'-o',str(exe)],cwd=r,check=True)
for mode in ('0','1','2','3','4'):subprocess.run([str(exe)],cwd=r,env={**os.environ,'CATHERINE_NATIVE_SORT':mode},check=True,timeout=90)
