#pragma once
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Opt-in, owned-process QA only. Capture the real maximum-up look direction,
// then keep that orientation while the native eye follows the player. Ordinary
// Beta play never enables this hook and receives the untouched camera arguments.
__attribute__((used)) volatile unsigned qa_native_camera_mode=0,qa_native_camera_count=0;
__attribute__((used)) volatile uint64_t qa_native_camera_records[16][8]={0};
__attribute__((used)) volatile uint64_t qa_native_camera_selected=0,qa_native_camera_frames=0;
__attribute__((used)) volatile float qa_native_camera_direction[3]={0};
static void catherine_qa_native_camera(Cpu *c){
 static int configured=-1;
 if(configured<0){const char *p=getenv("CATHERINE_QA_NATIVE_CAMERA");configured=p&&strcmp(p,"0");}
 if(!configured||!qa_native_camera_mode)return;
 if(!c->x[0]||!c->x[1]||!c->x[2])return;
 unsigned slot=0;
 while(slot<qa_native_camera_count&&qa_native_camera_records[slot][0]!=c->x[0])++slot;
 if(slot<16){
  if(slot==qa_native_camera_count)++qa_native_camera_count;
  qa_native_camera_records[slot][0]=c->x[0];qa_native_camera_records[slot][1]=c->x[30];
  for(unsigned i=0;i<3;++i){qa_native_camera_records[slot][2+i]=LD32(c->x[1]+16+4*i);qa_native_camera_records[slot][5+i]=LD32(c->x[2]+16+4*i);}
 }
 if(qa_native_camera_mode!=2||qa_native_camera_selected!=c->x[0])return;
 float target[3];
 for(unsigned i=0;i<3;++i){uint32_t bits=LD32(c->x[1]+16+4*i);float eye;memcpy(&eye,&bits,4);target[i]=eye+qa_native_camera_direction[i];if(!isfinite(target[i]))return;}
 for(unsigned i=0;i<3;++i){uint32_t bits;memcpy(&bits,&target[i],4);ST32(c->x[2]+16+4*i,bits);}
 ++qa_native_camera_frames;
}
