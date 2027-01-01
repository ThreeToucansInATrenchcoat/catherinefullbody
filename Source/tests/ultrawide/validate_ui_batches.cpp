// Exercises the actual replay adjustment against mixed native UI batches.
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>
#include "ultrawide_layout.h"
namespace fixture {
bool movie_active=false,menu_active=false,preserve_hud=false,field_hud=false,stage_world_hud=false,bar_hud=false,puzzle_hud=false;
int catherine_ui_canvas_centered(){return menu_active;}
int catherine_ui_canvas_preserve_hud(){return preserve_hud;}
int catherine_ui_canvas_field_hud(){return field_hud;}
int catherine_ui_canvas_stage_world_hud(){return stage_world_hud;}
int catherine_ui_canvas_bar_hud(){return bar_hud;}
int catherine_ui_canvas_puzzle_hud(){return puzzle_hud;}
int catherine_fullscreen_movie_active(){return movie_active;}
struct Upload { uint8_t* ptr=nullptr; };
struct DrawInputs {Upload vertex[15],index;unsigned used=1;unsigned index_type=1;};
constexpr unsigned VK_INDEX_TYPE_UINT32=1,VK_INDEX_TYPE_UINT16=0;
struct Cmd {int32_t i[4]{};uint64_t a[8]{};};
struct ShaderInfo {std::string hash;};
struct VkViewport {float x=0,y=720,width=1680,height=-720,minDepth=0,maxDepth=1;};
struct VkRect2D {struct {int32_t x=0,y=0;}offset;struct {uint32_t width=1680,height=720;}extent;};
struct Attribute {unsigned stream=0,format=34,offset=0;};
struct Stream {unsigned stride=24,divisor=0;};
struct Range {uint64_t address=0,size=0;};
struct State {std::vector<Attribute>attribs{{}};std::vector<Stream>streams{{}};Range vertex_buffers[16];uint64_t textures[2][1]{{0},{1}};}g_state;
struct {uint64_t done=0;}g_stats;
struct Image {unsigned controller_art_id=0;};
struct Texture {unsigned format=0x44,width=0,height=0;std::shared_ptr<Image> image=std::make_shared<Image>();}texture;
struct SamplerInfo {};
const uint8_t* guest_bytes(uint64_t address){return reinterpret_cast<const uint8_t*>(uintptr_t(address));}
void texture_for(uint64_t,uint64_t& result,SamplerInfo&){result=1;}
template<class T>const T* get(uint64_t){return &texture;}
void format_block(unsigned format,uint32_t& w,uint32_t& h,uint32_t& bytes){w=h=format==0x44?4:1;bytes=16;}
void log(const char*,...){assert(false && "Diagnostic logging is disabled in this test");}
std::deque<std::vector<uint8_t>>uploads;
Upload upload(const void* data,uint64_t size,unsigned){uploads.emplace_back(static_cast<const uint8_t*>(data),static_cast<const uint8_t*>(data)+size);return {uploads.back().data()};}
#include "ultrawide_ui_raster.inc"
struct Vertex {float x,y,z;uint32_t color;float u,v;};
std::vector<Vertex>vertices;
std::vector<uint32_t>indices;
void quad(float x,float y,float w,float h){
 const uint32_t base=uint32_t(vertices.size());
 for(auto xy:std::array<std::array<float,2>,4>{{{x,y},{x,y+h},{x+w,y+h},{x+w,y}}})vertices.push_back({xy[0],xy[1],0,0xffffffff,0,0});
 for(unsigned i:{0u,1u,2u,0u,2u,3u})indices.push_back(base+i);
}
void reset(){movie_active=false;menu_active=false;preserve_hud=false;field_hud=false;stage_world_hud=false;bar_hud=false;puzzle_hud=false;vertices.clear();indices.clear();uploads.clear();texture.format=0x44;texture.width=texture.height=0;texture.image->controller_art_id=0;}
DrawInputs inputs(){g_state.vertex_buffers[0]={uint64_t(uintptr_t(vertices.data())),vertices.size()*sizeof(Vertex)};DrawInputs in;in.vertex[0].ptr=reinterpret_cast<uint8_t*>(vertices.data());in.index.ptr=reinterpret_cast<uint8_t*>(indices.data());return in;}
Cmd command(){Cmd c;c.i[0]=int32_t(indices.size());return c;}
void same(float a,float b){assert(std::fabs(a-b)<.001f);}
}
int main(){
 using namespace fixture;
 const ShaderInfo sprite{"f772736a5b6f7087"};
 // Native bar draw 150684 batches a central mail icon and the bottom-left Esc.
 reset();quad(816,8,58,36);quad(84,660,120,32);auto original=vertices;
 auto in=inputs();VkViewport vp;VkRect2D sc;ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);
 assert(!uploads.empty()&&in.vertex[0].ptr!=reinterpret_cast<uint8_t*>(vertices.data()));
 same(vp.x,0);same(vp.width,1680);assert(!std::memcmp(vertices.data(),original.data(),vertices.size()*sizeof(Vertex)));
 auto* out=reinterpret_cast<const Vertex*>(in.vertex[0].ptr);
 for(unsigned i=0;i<vertices.size();++i){same(out[i].x,vertices[i].x*16.f/21.f+(i<4?200:0));same(out[i].y,vertices[i].y);assert(out[i].color==vertices[i].color);}
 // The same issue appears when a tutorial illustration shares an atlas draw
 // with the Autoplay Stop prompt: each keeps its own anchor and original size.
 reset();quad(147,62,133,32);quad(588,180,504,300);in=inputs();vp={};sc={};ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);
 out=reinterpret_cast<const Vertex*>(in.vertex[0].ptr);same(out[0].x,112);same(out[4].x,648);same(out[6].x-out[4].x,384);
 // Font strings keep one layout; separate glyph quads cannot split the line.
 reset();texture.format=0x25;quad(530,625,200,30);quad(950,625,200,30);in=inputs();vp={};sc={};ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);
 assert(uploads.empty());same(vp.x,200);same(vp.width,1280);
 // All four exact controller tutorial pictures always use the centre layout.
 for(unsigned identity:{1u,2u,3u,4u}){reset();texture.image->controller_art_id=identity;quad(150,180,400,300);in=inputs();vp={};sc={};ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);assert(uploads.empty());same(vp.x,200);same(vp.width,1280);}
 // Standard 16:9 never changes any input, viewport or clip rectangle.
 reset();quad(84,660,120,32);in=inputs();vp={0,720,1280,-720,0,1};sc.extent.width=1280;auto before=in.vertex[0].ptr;ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);assert(uploads.empty()&&in.vertex[0].ptr==before);same(vp.x,0);same(vp.width,1280);assert(sc.extent.width==1280);
 // Full-width lighting/fades remain full-width over the expanded game world.
 reset();quad(0,0,1680,720);in=inputs();vp={};sc={};ultrawide_ui_raster(in,command(),4,true,ShaderInfo{"52421ce0a854d776"},vp,sc);assert(uploads.empty());same(vp.width,1680);
 reset();quad(0,0,1680,720);in=inputs();vp={};sc={};ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);assert(uploads.empty());same(vp.x,0);same(vp.width,1680);
 reset();quad(-1,-1,2,2);in=inputs();vp={};sc={};ultrawide_ui_raster(in,command(),5,true,ShaderInfo{"52421ce0a854d776"},vp,sc);assert(uploads.empty());same(vp.x,0);same(vp.width,1680);
 // Exact native tutorial backdrop geometry: lower shade and two side gradients.
 reset();quad(-13.125f,440,1719.375f,300);in=inputs();vp={};sc={};ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);assert(uploads.empty());same(vp.x,0);same(vp.width,1680);
 reset();quad(122.062f,0,717.938f,720);quad(840,0,717.938f,720);in=inputs();vp={};sc={};ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);assert(uploads.empty());same(vp.x,0);same(vp.width,1680);
 // e009_010, MSG_001: the postprocess covers the world even with centred dialogue.
 for(float h:{720.f,1440.f})for(float aspect:{21.f/9.f,32.f/9.f}){
  reset();menu_active=true;const float w=std::round(h*aspect);
  quad(0,0,w*w,h*h);in=inputs();vp={0,h,w,-h,0,1};sc={{0,0},{uint32_t(w),uint32_t(h)}};
  Cmd strip{};strip.i[1]=4;
  ultrawide_ui_raster(in,strip,5,false,ShaderInfo{"093a5ab71a472c34"},vp,sc);
  same(vp.x,0);same(vp.width,w);assert(sc.offset.x==0 && sc.extent.width==uint32_t(w));
 }
 // Pausing a story retains full-width shading but centres individual controls.
 for(float w:{1680.f,2560.f})for(bool lower:{false,true}){
  reset();menu_active=true;
  texture.width=lower?32:64;texture.height=lower?512:32;
  if(lower)quad(-w/128,440,w*1310/1280,300);else quad(0,0,w,720);
  in=inputs();vp={0,720,w,-720,0,1};sc={{0,0},{uint32_t(w),720}};
  ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);
  same(vp.x,0);same(vp.width,w);assert(sc.extent.width==uint32_t(w));
 }
 reset();menu_active=true;quad(680,300,320,120);
 in=inputs();vp={};sc={};ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);
 same(vp.x,200);same(vp.width,1280);
 // Decoded fullscreen FMVs and their overlays stay in the centred 16:9 area.
 const ShaderInfo movie_fragment{"eaf335c3d6a05d48"};
 reset();movie_active=true;quad(0,0,1680,720);in=inputs();vp={};sc={};ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc,&movie_fragment);assert(uploads.empty());same(vp.x,200);same(vp.width,1280);assert(sc.offset.x==200 && sc.extent.width==1280);
 reset();movie_active=true;quad(40,20,200,180);in=inputs();vp={};sc={};ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);assert(uploads.empty());same(vp.x,200);same(vp.width,1280);
 reset();quad(0,0,1680,720);in=inputs();vp={};sc={};ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc,&movie_fragment);same(vp.x,0);same(vp.width,1680);
 // Text glyph width/height must stay proportional for every pixel-space
 // shader at both common internal heights and all supported aspect ratios.
 for(const char* hash:{"093a5ab71a472c34","52421ce0a854d776","547f47aa1b8f8b25","819bbd71bc75ab0f","81aee33294d6263a","f772736a5b6f7087"})
 for(float height:{720.f,1440.f})for(float aspect:{16.f/9.f,21.f/9.f,32.f/9.f}){
  reset();texture.format=0x25;const float width=height*aspect,canvas=height*16.f/9.f;
  const float glyph_width=28*height/720, glyph_height=32*height/720;
  quad(width*.5f,height*.5f,glyph_width*width/canvas,glyph_height);in=inputs();vp={0,height,width,-height,0,1};sc={{0,0},{uint32_t(width),uint32_t(height)}};
  ultrawide_ui_raster(in,command(),4,true,ShaderInfo{hash},vp,sc);
  same((vertices[2].x-vertices[0].x)*vp.width/width,glyph_width);same(vertices[2].y-vertices[0].y,glyph_height);same(vp.height,-height);
 }
 // A panel is one authored object: corners, edge strips, highlight and text
 // may share an atlas batch but must never acquire different HUD anchors.
 reset();menu_active=true;quad(150,180,30,180);quad(600,180,480,20);quad(1500,180,30,180);in=inputs();vp={};sc={};ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);assert(uploads.empty());same(vp.x,200);same(vp.width,1280);
 // Full-canvas menu lettering is art, not a stretchable gameplay backdrop.
 reset();menu_active=true;quad(0,0,1680,720);in=inputs();vp={};sc={};ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);assert(uploads.empty());same(vp.x,200);same(vp.width,1280);
 // A world overlay can batch its dialogue underline and currency plate.
 // Preserve the currency at the outer right while the entire dialogue group
 // (including speaker and end icon) retains the centred native canvas.
 for(float aspect:{21.f/9.f,32.f/9.f}) {
  reset();menu_active=preserve_hud=true;const float w=720*aspect,scale=1280/w,margin=(w-1280)*.5f;
  quad(w*.10f,650,w*.12f,8);quad(w*.86f,45,w*.12f,40);
  in=inputs();vp={0,720,w,-720,0,1};sc={{0,0},{uint32_t(w),720}};
  ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);assert(!uploads.empty());
  out=reinterpret_cast<const Vertex*>(in.vertex[0].ptr);
  same(out[0].x,vertices[0].x*scale+margin);
  same(out[4].x,vertices[4].x*scale+w-1280);
  same(out[6].x-out[4].x,w*.12f*scale);
  // Currency digits use their own font batch and the same right-edge anchor.
  reset();menu_active=preserve_hud=true;texture.format=0x25;quad(w*.90f,55,w*.06f,24);
  in=inputs();vp={0,720,w,-720,0,1};sc={{0,0},{uint32_t(w),720}};
  ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);same(vp.x,w-1280);same(vp.width,1280);
  // A target on either side of the camera uses the projected field canvas;
  // the shared Esc atlas draw continues to use the outer-left HUD anchor.
  for(float target:{.12f,.78f}) {
   reset();menu_active=preserve_hud=field_hud=true;
   quad(w*target,240,w*.08f,60);quad(w*.04f,665,w*.07f,24);
   in=inputs();vp={0,720,w,-720,0,1};sc={{0,0},{uint32_t(w),720}};
   ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);out=reinterpret_cast<const Vertex*>(in.vertex[0].ptr);
   assert(!uploads.empty());same(out[0].x,vertices[0].x*scale+margin);same(out[4].x,vertices[4].x*scale);
  }
 }
 // The complete seated-bar controls panel must share its right-edge anchor.
 for(float aspect:{21.f/9.f,32.f/9.f}) {
  reset();menu_active=preserve_hud=bar_hud=true;
  const float w=720*aspect;quad(w*.78f,24,w*.18f,125);quad(w*.80f,117,w*.13f,25);
  in=inputs();vp={0,720,w,-720,0,1};sc={{0,0},{uint32_t(w),720}};
  ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);same(vp.x,w-1280);same(vp.width,1280);
 }
 // Native world-intro HUD and stage title share a fade but retain separate layouts.
 for(float aspect:{21.f/9.f,32.f/9.f}) {
  reset();menu_active=preserve_hud=stage_world_hud=true;
  const float w=720*aspect,scale=1280/w,margin=(w-1280)*.5f;
  quad(w*.04f,30,w*.21f,80); // autoplay
  quad(w*.055f,225,w*.035f,390); // minimap and lower prompts
  quad(w*.81f,45,w*.15f,45); // currency
  quad(w*.70f,105,w*.28f,120); // combo
  quad(w*.46f,178,w*.20f,52); // stage heading
  quad(w*.51f,238,w*.35f,120); // stage name
  quad(w*.71f,380,w*.15f,30); // floor subtitle
  in=inputs();vp={0,720,w,-720,0,1};sc={{0,0},{uint32_t(w),720}};
  ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);assert(!uploads.empty());
  out=reinterpret_cast<const Vertex*>(in.vertex[0].ptr);
  for(unsigned group=0;group<7;++group) {
   const float anchor=group<2?0.f:group<4?w-1280:margin;
   same(out[group*4].x,vertices[group*4].x*scale+anchor);
   same(out[group*4+2].x-out[group*4].x,(vertices[group*4+2].x-vertices[group*4].x)*scale);
  }
 }
 // Actual tutorial atlas batches combine outer HUD sprites and the advance icon.
 for(float aspect:{21.f/9.f,32.f/9.f}) {
  reset();menu_active=preserve_hud=puzzle_hud=true;
  const float w=720*aspect,scale=1280/w,margin=(w-1280)*.5f;
  quad(w*.04f,30,w*.21f,80);quad(w*.055f,225,w*.035f,390);
  quad(w*.81f,45,w*.15f,45);quad(w*.70f,105,w*.28f,120);
  quad(w*.86f,645,w*.015f,40); // advance icon after the caption
  in=inputs();vp={0,720,w,-720,0,1};sc={{0,0},{uint32_t(w),720}};
  ultrawide_ui_raster(in,command(),4,true,sprite,vp,sc);assert(!uploads.empty());
  out=reinterpret_cast<const Vertex*>(in.vertex[0].ptr);
  for(unsigned group=0;group<5;++group) {
   const float anchor=group<2?0.f:group<4?w-1280:margin;
   same(out[group*4].x,vertices[group*4].x*scale+anchor);
  }
 }
 std::puts("PASS: mixed HUD/menu batches, stable world-intro HUD and title, font spacing, tutorial art, fullscreen effects and unchanged 16:9 inputs");
}
