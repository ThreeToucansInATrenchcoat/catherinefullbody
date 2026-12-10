#include "cpu.h"
#include <stdint.h>
#include <string.h>
void*gauge_memory(uint64_t,size_t,unsigned);void gauge_private_begin(uint64_t,size_t);void gauge_private_end(void);void gauge_test_applied(void);
#define CATHERINE_GAUGE_PRIVATE_BEGIN(p,n) gauge_private_begin(p,n)
#define CATHERINE_GAUGE_PRIVATE_END() gauge_private_end()
#define CATHERINE_GAUGE_TEST_APPLIED() gauge_test_applied()
#undef LD8
#undef LD16
#undef LD32
#undef LD64
#undef LD128
#undef ST8
#undef ST16
#undef ST32
#undef ST64
#undef ST128
static uint8_t gauge_read8(uint64_t p){uint8_t v;memcpy(&v,gauge_memory(p,1,0),1);return v;}
#define LD8(p) gauge_read8(p)
static uint16_t gauge_read16(uint64_t p){uint16_t v;memcpy(&v,gauge_memory(p,2,0),2);return v;}
#define LD16(p) gauge_read16(p)
static uint32_t gauge_read32(uint64_t p){uint32_t v;memcpy(&v,gauge_memory(p,4,0),4);return v;}
#define LD32(p) gauge_read32(p)
static uint64_t gauge_read64(uint64_t p){uint64_t v;memcpy(&v,gauge_memory(p,8,0),8);return v;}
#define LD64(p) gauge_read64(p)
static u128 gauge_read128(uint64_t p){u128 v;memcpy(&v,gauge_memory(p,16,0),16);return v;}
#define LD128(p) gauge_read128(p)
static void gauge_write8(uint64_t p,uint8_t v){memcpy(gauge_memory(p,1,1),&v,1);}
#define ST8(p,v) gauge_write8(p,(uint8_t)(v))
static void gauge_write16(uint64_t p,uint16_t v){memcpy(gauge_memory(p,2,1),&v,2);}
#define ST16(p,v) gauge_write16(p,(uint16_t)(v))
static void gauge_write32(uint64_t p,uint32_t v){memcpy(gauge_memory(p,4,1),&v,4);}
#define ST32(p,v) gauge_write32(p,(uint32_t)(v))
static void gauge_write64(uint64_t p,uint64_t v){memcpy(gauge_memory(p,8,1),&v,8);}
#define ST64(p,v) gauge_write64(p,(uint64_t)(v))
static void gauge_write128(uint64_t p,u128 v){memcpy(gauge_memory(p,16,1),&v,16);}
#define ST128(p,v) gauge_write128(p,(u128)(v))
#define CATHERINE_NATIVE_GAUGE_IMPLEMENTATION 1
#include "native_gauge_curve.h"

unsigned gauge_test_state(void){return ng.active|(ng.armed<<1)|(ng.blocked<<2);}

/* conversion-test-only exports */
#include <stdio.h>
unsigned gauge_test_needle(const Cpu*c,const NeedleOperands*i,float p,NeedleVisual*v,NeedleBoardOutput*b){needle_curve(c,i,p,1,v);return needle_board_curve(c,i,p,1,b);}
unsigned gauge_test_D(const Cpu*c,const GaugeDInput*i,uint32_t*out){return gauge_D_curve(c,i,out);}
