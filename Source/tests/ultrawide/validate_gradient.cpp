// Exercise the actual lighting-grid replay adjustment at native and ultrawide sizes.
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
struct Upload { uint8_t* ptr=nullptr; };
struct DrawInputs { Upload vertex[15],index; unsigned used=1,index_type=0; };
struct Cmd { int i[4]{126,0,0,1}; uint64_t a[8]{}; unsigned mask=0; };
struct ShaderInfo { std::string hash; };
struct VkExtent2D { uint32_t width,height; };
constexpr unsigned VK_INDEX_TYPE_UINT16=0;
struct BlendTarget { unsigned src_rgb=5,dst_rgb=2,eq_rgb=3; };
struct Attrib { unsigned stream,format,offset; };
struct Stream { unsigned stride=16,divisor=0; };
struct Range { uint64_t address=0,size=1152; };
struct State {
 BlendTarget blend[1];struct { bool blend_enable[1]{true}; } color;
 bool has_viewport=true;int32_t viewport[4]{};
 std::vector<Attrib> attribs{{0,34,0},{0,37,12}};
 std::vector<Stream> streams{{}};Range vertex_buffers[15];
} g_state;
const uint8_t* guest_bytes(uint64_t a){return reinterpret_cast<const uint8_t*>(uintptr_t(a));}
unsigned index_size(unsigned){return 2;}
std::vector<uint8_t> copied;
Upload upload(const void* p,size_t n,unsigned){copied.assign(static_cast<const uint8_t*>(p),static_cast<const uint8_t*>(p)+n);return {copied.data()};}
#include "screen_gradient_fit.inc"
struct Vertex { float x,y,z;uint32_t color; };
int main(){
 std::array<Vertex,72> grid;
 for(unsigned y=0;y<8;++y)for(unsigned x=0;x<9;++x)grid[y*9+x]={x*240.f,y*(1080.f/7),.2f,0x11223344u+y*9+x};
 const auto original=grid;std::array<uint16_t,126> indices{};for(unsigned i=0;i<126;++i)indices[i]=i%72;
 const ShaderInfo vs{"52421ce0a854d776"},fs{"8b7d1022ca3c42ff"};
 for(VkExtent2D extent: {VkExtent2D{1280,720},{1920,1080},{2560,1440},{1680,720},{2560,720},{3360,1440},{5120,1440}}){
  copied.clear();g_state.viewport[2]=extent.width;g_state.viewport[3]=extent.height;
  DrawInputs in;in.vertex[0].ptr=reinterpret_cast<uint8_t*>(grid.data());in.index.ptr=reinterpret_cast<uint8_t*>(indices.data());
  fit_screen_gradient(in,Cmd{},5,true,vs,&fs,extent);
  const bool unchanged=extent.width<=1920&&extent.width*9==extent.height*16;
  assert(copied.empty()==unchanged);assert(!std::memcmp(grid.data(),original.data(),sizeof grid));
  if(!unchanged){auto* out=reinterpret_cast<const Vertex*>(in.vertex[0].ptr);for(unsigned i=0;i<72;++i){assert(std::abs(out[i].x-original[i].x*extent.width/1920)<.001f);assert(std::abs(out[i].y-original[i].y*extent.height/1080)<.001f);assert(out[i].z==original[i].z&&out[i].color==original[i].color);}}
 }
 // A different shader or malformed grid must retain its geometry.
 for(bool bad_shader:{false,true}){copied.clear();DrawInputs in;in.vertex[0].ptr=reinterpret_cast<uint8_t*>(grid.data());in.index.ptr=reinterpret_cast<uint8_t*>(indices.data());if(!bad_shader)grid[8].x=1900;g_state.viewport[2]=2560;g_state.viewport[3]=720;fit_screen_gradient(in,Cmd{},5,true,vs,bad_shader?&vs:&fs,{2560,720});assert(copied.empty());grid=original;}
}
