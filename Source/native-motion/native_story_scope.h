#pragma once
#include <stdint.h>

namespace catherine::native_motion {
// The event root owns this typed singleton only while an authored scene is
// active. Recheck its identity/phase; never retain an actor or loader request.
template<class Reader> bool story_scope(Reader&& read){
 uint64_t task=0,vt=0,rechecked=0;uint32_t state[5]{};
 if(!read(0x7000d000b8ull,&task,8)||task<0x10000||task>0x7ffffffff000ull||(task&7)||
    !read(task,&vt,8)||vt!=0x7000932c58ull||!read(task+0xc,state,sizeof state)||
    !state[0]||state[0]>=10000||state[1]>=1000||state[2]!=1||!state[4]||state[4]>=0x80000000u)return false;
 uint32_t phase=0;
 return read(0x7000d000b8ull,&rechecked,8)&&rechecked==task&&
        read(task,&rechecked,8)&&rechecked==vt&&read(task+0x14,&phase,4)&&phase==1;
}
}
