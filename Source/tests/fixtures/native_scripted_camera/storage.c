#include "cpu.h"
#include "simd.h"
extern unsigned char* scripted_fixture_mem(uint64_t);
#undef LD8
#undef LD32
#undef LD64
#undef ST32
#define LD8(p) (*(uint8_t*)scripted_fixture_mem(p))
#define LD32(p) (*(uint32_t*)scripted_fixture_mem(p))
#define LD64(p) (*(uint64_t*)scripted_fixture_mem(p))
#define ST32(p,v) (*(uint32_t*)scripted_fixture_mem(p)=(uint32_t)(v))
#define CATHERINE_SCRIPTED_BOSS_CAMERA_IMPLEMENTATION
#include "native_scripted_boss_camera.h"

void scripted_fixture_evaluate(const Cpu*c,const uint32_t*current,const uint32_t*desired,const uint32_t*base,uint32_t multiplier,float p,uint32_t*out){sc_evaluate(c,current,desired,base,multiplier,p,out);}

unsigned scripted_fixture_cold_owner(void){
 uint64_t saved_owner=sc_owner_thread,saved_thread=sc_thread;ScriptCameraEvent saved[16];memcpy(saved,sc_events,sizeof saved);
 sc_owner_thread=0;sc_thread=0;memset(sc_events,0,sizeof sc_events);
 /* Deliberately live matching record: a cold helper must refuse BEFORE scanning. */
 sc_events[0].valid=1;sc_events[0].owner=0x1234;sc_events[0].generation=catherine_scripted_boss_camera_generation();
 Cpu c={0};unsigned result=catherine_scripted_boss_camera_hold_completion(&c,0x1234);
 memcpy(sc_events,saved,sizeof saved);sc_owner_thread=saved_owner;sc_thread=saved_thread;return result;
}
