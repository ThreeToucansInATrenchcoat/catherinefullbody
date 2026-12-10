#define main enabled_main_unused
#include "full-test.cpp"
#undef main
int main(){unsigned frames=0,completed=0;for(unsigned phase:{4u,6u})for(unsigned d:{0u,1u})for(unsigned rate:{30u,60u,120u,240u}){
 high=rate!=30;legacy=0;catherine_timing_publish(fb(.2f));setup_full(phase,0,18,d);
 for(unsigned n=0;n<300;n++){float step=(n>=5&&n<8)?0.f:1.f/rate;catherine_timing_publish(fb(step));tick=actual_timing_tick();fraction=catherine_timing_progress();compare_frame(false);frames++;assert(core_reads==0&&bridge_hits==0);if(LD32((uintptr_t)job+8)!=phase){completed++;break;}}
 }assert(completed==16);printf("DISABLED actual4/6 frames%u complete%u SourcefullCPU/SDK/cache/calls exact ZEROcoreGuestReads PASS\n",frames,completed);}
