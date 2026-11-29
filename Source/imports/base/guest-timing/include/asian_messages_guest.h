#pragma once
#include "pc_localization.h"
#include <stdint.h>
#include <string.h>
static const uint32_t catherine_asian_generic_C[] = {0u,1u,2u,3u,4u,5u,6u,7u,8u,9u,10u,11u,12u,13u,14u,15u,16u,17u,18u,19u,20u,21u,22u,23u,24u,25u,26u,27u,28u,29u,30u,31u,32u,33u,34u,35u,36u,37u,38u,39u,40u,41u,42u,43u,44u,45u,46u,47u,48u,49u,50u,51u,52u,53u,54u,55u,56u,57u,58u,59u,60u,61u,62u,63u,64u,65u,66u,67u,68u,69u,70u,71u,72u,73u,74u,75u,76u,77u,78u,79u,80u,81u,82u,83u,84u,85u,86u,87u,88u,89u,90u,91u,92u,93u,94u,95u,96u,97u,98u,99u,100u,101u,102u,103u,104u,105u,106u,107u,108u,109u,110u,111u,112u,113u,114u,115u,116u,117u,118u,119u,120u,121u,122u,123u,124u,125u,126u,127u,128u,129u,130u,131u,4294967295u,4294967295u,4294967295u,132u};
static const unsigned catherine_asian_generic_C_count=133, catherine_asian_generic_C_size=23640;
static const uint32_t catherine_asian_generic_K[] = {0u,1u,2u,3u,4u,5u,6u,7u,8u,9u,10u,11u,12u,13u,14u,15u,16u,17u,18u,19u,20u,21u,22u,23u,24u,25u,26u,27u,28u,29u,30u,31u,32u,33u,34u,35u,36u,37u,38u,39u,40u,41u,42u,43u,44u,45u,46u,47u,48u,49u,50u,51u,52u,53u,54u,55u,56u,57u,58u,59u,60u,61u,62u,63u,64u,65u,66u,67u,68u,69u,70u,71u,72u,73u,74u,75u,76u,77u,78u,79u,80u,81u,82u,83u,84u,85u,86u,87u,88u,89u,90u,91u,92u,93u,94u,95u,96u,97u,98u,99u,100u,101u,102u,103u,104u,105u,106u,107u,108u,109u,110u,111u,112u,113u,114u,115u,116u,117u,118u,119u,120u,121u,122u,123u,124u,125u,126u,127u,128u,129u,130u,131u,4294967295u,4294967295u,4294967295u,132u};
static const unsigned catherine_asian_generic_K_count=133, catherine_asian_generic_K_size=29088;
static unsigned catherine_asian_generic_id(uint64_t bank,unsigned id) {
 if(!bank||id>=sizeof(catherine_asian_generic_C)/sizeof(*catherine_asian_generic_C))return id;
 const int language=catherine_text_language_index();const unsigned count=language==7?catherine_asian_generic_K_count:catherine_asian_generic_C_count,size=language==7?catherine_asian_generic_K_size:catherine_asian_generic_C_size;
 if(LD32(bank)!=16||LD32(bank+4)!=count||LD32(bank+8)!=size)return id;
 unsigned first=LD32(bank+16);if(first>=size-40||memcmp((const void*)(uintptr_t)(bank+first+4),"MSG_2P_error_Babel",18))return id;
 return language==7?catherine_asian_generic_K[id]:catherine_asian_generic_C[id];
}
