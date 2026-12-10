
#include "native_shake_admission.h"
static uint32_t bits(float x){uint32_t b;memcpy(&b,&x,4);return b;}
int main(void){uint32_t event[5]={1,2,3,4,5},before[2]={0,0},after[2]={0,0};float out[2]={0,0};uint32_t dt=bits(.001f);NativeShakeOwner*q=native_shake_begin(1,2,event,((uint64_t)1<<32)|dt,dt,1);if(!q||!native_shake_publish(q,before,after,dt,0,out))return 1;native_shake_lifetime_forget(1);return native_shake_owners[0].valid?2:0;}
