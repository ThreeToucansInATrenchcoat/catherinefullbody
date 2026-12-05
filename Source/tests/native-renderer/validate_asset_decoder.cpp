
#include "miniz.h"
#include "libdeflate.h"
#include <vector>
#include <fstream>
#include <cstdio>
#include <cstdlib>
#include <chrono>
#include <cstring>
#include <immintrin.h>
struct Block{uint32_t size,crc;std::vector<unsigned char> compressed,a,b;};
volatile uint64_t sink;
int main(int argc,char**argv){if(argc!=2)return 2;std::ifstream input(argv[1],std::ios::binary);uint32_t count;input.read((char*)&count,4);std::vector<Block> blocks(count);uint64_t bytes=0;
 for(auto&b:blocks){uint32_t n;input.read((char*)&n,4);input.read((char*)&b.size,4);input.read((char*)&b.crc,4);b.compressed.resize(n);b.a.resize(b.size+32,0xcd);b.b.resize(b.size+32,0xcd);input.read((char*)b.compressed.data(),n);bytes+=b.size;}if(!input)std::abort();auto*d=libdeflate_alloc_decompressor();if(!d)std::abort();unsigned checks=0;
 for(auto&b:blocks){unsigned csr=_mm_getcsr();size_t used=0,produced=0;size_t old=tinfl_decompress_mem_to_mem(b.a.data(),b.size,b.compressed.data(),b.compressed.size(),0);auto result=libdeflate_deflate_decompress_ex(d,b.compressed.data(),b.compressed.size(),b.b.data(),b.size,&used,&produced);
  if(old!=b.size||result!=LIBDEFLATE_SUCCESS||used!=b.compressed.size()||produced!=b.size||b.a!=b.b||mz_crc32(0,b.a.data(),b.size)!=b.crc||libdeflate_crc32(0,b.b.data(),b.size)!=b.crc||_mm_getcsr()!=csr)std::abort();++checks;
  uint32_t rolling_old=0,rolling_new=0;for(size_t at=0;at<b.size;at+=997){size_t n=std::min(size_t(997),size_t(b.size)-at);rolling_old=mz_crc32(rolling_old,b.a.data()+at,n);rolling_new=libdeflate_crc32(rolling_new,b.b.data()+at,n);}if(rolling_old!=b.crc||rolling_new!=b.crc)std::abort();++checks;
 }
 std::printf("PASS %u block/rolling-CRC/FP-state comparisons on %llu bytes\n",checks,(unsigned long long)bytes);
 libdeflate_free_decompressor(d);
}
