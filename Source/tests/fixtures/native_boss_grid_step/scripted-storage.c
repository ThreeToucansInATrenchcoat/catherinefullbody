#include "cpu.h"
#include "simd.h"
#include "boss_camera_presentation.h"
extern unsigned char* scripted_bridge_mem(uint64_t);
#undef LD8
#undef LD32
#undef LD64
#define LD8(p) (*(uint8_t*)scripted_bridge_mem(p))
#define LD32(p) (*(uint32_t*)scripted_bridge_mem(p))
#define LD64(p) (*(uint64_t*)scripted_bridge_mem(p))
#define CATHERINE_SCRIPTED_BOSS_CAMERA_IMPLEMENTATION
#include "native_scripted_boss_camera.h"
uint64_t catherine_scripted_boss_camera_generation(void){return catherine_boss_camera_generation();}
