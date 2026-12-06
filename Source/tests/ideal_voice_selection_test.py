from pathlib import Path
import re,json,subprocess
r=Path(__file__).resolve().parents[2];m=json.loads((r/'Source/build-manifest.json').read_text())
p=r/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/event-movie-fade-boundary-1795293775599735300/candidate/main1-gesture-stage-skip.c'
source=p.read_text();func=source[source.index('void f_70000355d0(Cpu *c) {'):];func=func[:func.index('\nvoid f_',1)]
phone=r/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/phone-state5-unit-1795295619356223200/candidate/main0-phone-recurrence.c'
tutorial=phone.read_text();tutorial=tutorial[tutorial.index('void f_7000027080(Cpu *c) {'):];tutorial=tutorial[:tutorial.index('\nvoid f_',1)]
bathroom=phone.read_text();bathroom=bathroom[bathroom.index('void f_700002a160(Cpu *c) {'):];bathroom=bathroom[:bathroom.index('\nvoid f_',1)]
func+='\n'+tutorial+'\n'+bathroom
calls=sorted(set(re.findall(r'\b(f_7000[0-9a-f]+)\(c\)',func)))
header='#include "cpu.h"\n#include <windows.h>\n#include <assert.h>\n#include <stdio.h>\nstatic unsigned char game[0xd000];\nstatic unsigned samples;\nstatic unsigned char environment[0x350000], system_state[0x100];\nstatic unsigned bathroom_voice;\n'
header+='\n'.join('void '+f+'(Cpu *c);' for f in calls)+'\n'
stubs='\n'.join('void '+f+'(Cpu *c){'+('++samples;' if f=='f_70002770d0' else 'c->x[0]=1;' if f=='f_7000010c10' else 'c->x[0]=3;' if f=='f_700000f4d0' else 'c->x[0]=0;' if f=='f_70000092b0' else 'if(c->x[0]==(uintptr_t)environment+0x344cc8)bathroom_voice=c->x[1];' if f=='f_700000a700' else 'c->x[0]=(uintptr_t)environment;' if f=='f_700009eeb0' else 'c->x[0]=(uintptr_t)game;' if f=='f_700009bed0' else 'c->x[0]=1;' if f=='f_7000072a70' else 'c->x[0]=0;' if f=='f_7000072b10' else '(void)c;')+'}' for f in calls)
test=r'''
void rt_udf(Cpu *c,uint64_t pc){abort();}
int main(void){
 assert(VirtualAlloc((void*)0x70007a0000ull,0x1000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
 assert(VirtualAlloc((void*)0x7000cc9000ull,0x1000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
 unsigned char owner[0x300]={0},stack[4096];
 for(unsigned temporary=0;temporary<2;++temporary)for(unsigned voice=0;voice<14;++voice){
  memset(owner,0,sizeof owner);memset(game,0,sizeof game);
  ST32((uintptr_t)game+0xc914,3);ST8((uintptr_t)owner+0x238,1);
  ST8((uintptr_t)owner+0x23a,temporary);ST32((uintptr_t)owner+0x138,voice);
  Cpu c={0};c.x[0]=(uintptr_t)owner;c.sp=(uintptr_t)(stack+sizeof stack);
  f_70000355d0(&c);
  assert(LD32((uintptr_t)game+0xc914)==voice);
  if(temporary){assert(LD32((uintptr_t)game+0xce6c)==voice);ST8((uintptr_t)game+0xce6a,0);assert(LD32((uintptr_t)game+0xc914)==voice);}
 }
 unsigned char pad[32]={0};ST64(0x7000cc9070ull,(uintptr_t)pad);
 memset(owner,0,sizeof owner);ST32((uintptr_t)owner+0x138,9);
 Cpu c={0};c.x[0]=(uintptr_t)owner;c.sp=(uintptr_t)(stack+sizeof stack);
 ST32((uintptr_t)pad+4,0x8000);f_70000355d0(&c);assert(samples==0);
 c.x[0]=(uintptr_t)owner;ST32((uintptr_t)pad+4,0x1000);f_70000355d0(&c);assert(samples==1);
 // Execute the actual phone/tutorial initialization with each chosen voice.
 // The regional config test separately guarantees the Japanese flag is 1.
 ST64(0x7000cc9058ull,(uintptr_t)environment);
 ST64(0x7000cc9060ull,(uintptr_t)system_state);
 for(unsigned temporary=0;temporary<2;++temporary)for(unsigned voice=0;voice<14;++voice){
  memset(game,0,sizeof game);game[0x301]=1;game[0xce6a]=temporary;
  ST32((uintptr_t)game+0xc914,voice);ST32((uintptr_t)game+0xce6c,voice);
  Cpu t={0};t.x[0]=(uintptr_t)owner;t.sp=(uintptr_t)(stack+sizeof stack);
  f_7000027080(&t);
  assert(LD32((uintptr_t)game+0xce6c)==voice);
  assert(LD32((uintptr_t)game+0xc914)==voice);
 }
 for(unsigned japanese=0;japanese<2;++japanese){
  memset(environment,0,sizeof environment);game[0x301]=japanese;bathroom_voice=99;
  Cpu b={0};b.x[0]=(uintptr_t)environment;b.sp=(uintptr_t)(stack+sizeof stack);
  f_700002a160(&b);
  assert(bathroom_voice==(japanese?12:0));
 }
 puts("PASS native bathroom: Ideal Voice is available for Japanese audio only");
 puts("PASS phone tutorial: all 14 Japanese voices survive initialization");
 puts("PASS native voice handler: all 14 voices persist in both paths; Sample Voice uses the top-face action and ignores the left-face action");
}
'''
out=r/'Build/ideal-voice/native-commit.c';out.parent.mkdir(parents=True,exist_ok=True);out.write_text(header+func+stubs+test)
exe=out.with_suffix('.exe');subprocess.run([m['compiler'],'-std=c11','-O1','-UNDEBUG','-I'+str(r/'Source/imports/base/dev-start/runtime-nofn'),str(out),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
