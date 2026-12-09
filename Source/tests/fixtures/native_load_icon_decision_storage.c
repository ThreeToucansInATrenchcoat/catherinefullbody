#include "cpu.h"
extern unsigned char*alpha_memory(uint64_t);
#undef LD32
#define LD32(p) (*(uint32_t*)alpha_memory(p))
#define catherine_native_load_icon_bits_qa harness_real_icon_bits_qa
#define CATHERINE_NATIVE_LOAD_ICON_QA_IMPLEMENTATION 1
#include "qa_native_load_icon.h"
