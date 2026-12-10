#define main enabled_main_unused
#include "full-test.cpp"
#undef main
int main(){unsigned frames=0,completed=0;for(unsigned d:{0u,1u})for(unsigned rate:{30u,60u,120u,240u}){
 high=rate!=30;legacy=0;catherine_timing_publish(fb(.2f));setup_full(5,0,32,d);for(auto&v:entry5)ST32((uintptr_t)job+v[0],v[1]);ST8((uintptr_t)job+0xd,d);
 for(unsigned n=0;n<600;n++){float step=(n>=5&&n<8)?0.f:1.f/rate;catherine_timing_publish(fb(step));tick=actual_timing_tick();fraction=catherine_timing_progress();phase5_frame(false);frames++;assert(core_reads==0&&bridge_hits==0);if(LD32((uintptr_t)job+8)!=5){completed++;break;}}
 }assert(completed==8);printf("DISABLED actual5/D frames%u complete%u SourcefullCPU/SDK/cache/calls/facing exact ZEROcoreGuestReads PASS\n",frames,completed);}
