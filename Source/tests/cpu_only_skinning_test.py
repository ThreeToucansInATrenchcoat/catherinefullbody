"""Exercise the real dispatch router: skinning never reaches GPU compute, even on rejection."""
from pathlib import Path
import json,subprocess
R=Path(__file__).resolve().parents[2];D=R/'Build/cpu-only-skinning-tests';D.mkdir(exist_ok=True)
s=(R/'Source/native-renderer/nvn_draw_native_depth.cpp').read_text();start=s.index('void dispatch(VkCommandBuffer cb, const Cmd& c) {');end=s.index('void vertex_read_barrier(',start);dispatch=s[start:s.rfind('\n',start,end)]
w=(R/'Source/native-renderer/nvn_written_sheep.cpp').read_text();classifier=w[w.index('bool cpu_skin_shader('):w.index('\nvoid report_cpu_character_fallback(')]
fixture=r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <cstdio>
#include <vulkan/vulkan.h>
namespace perf22{enum {DispSkin,DispMorph};struct Scope{Scope(int){}};void seq(char){}}
namespace nx::nvn::replay {
struct ShaderInfo{std::string hash;};
struct Cmd{uint64_t i[3]{1,1,1},a[1]{};unsigned n=0;};
struct ProgramLayout{};
struct {const ShaderInfo*compute_shader=nullptr;}g_state;
struct {unsigned dispatches=0;}g_stats;
static unsigned cpu_calls=0,gpu_calls=0,pipeline_calls=0,rejections=0;
static bool cpu_accept=true,indirect_ready=true;
namespace engine_vk{bool dispatch_present(const Cmd&){return false;}VkDispatchIndirectCommand decode_dispatch(const Cmd&){return{1,1,1};}}
const uint8_t*guest_bytes(uint64_t p){return reinterpret_cast<const uint8_t*>(p);}
bool cpu_indirect_dispatch_groups(const uint8_t*p,uint32_t&x,uint32_t&y,uint32_t&z){if(!indirect_ready)return false;memcpy(&x,p,4);memcpy(&y,p+4,4);memcpy(&z,p+8,4);return true;}
void trace_compute_once(const ShaderInfo*,uint32_t,uint32_t,uint32_t){}void trace_nan_dispatch(const ShaderInfo*){}
void draw_end_rendering(VkCommandBuffer,int){}void cpu_character_dispatch_begin(){}void written_pose_dispatch_begin(){}
void written_pose_dispatch_complete(const ShaderInfo&,uint32_t,bool){}
bool try_cpu_skin(const ShaderInfo&,uint32_t,uint32_t,uint32_t){++cpu_calls;return cpu_accept;}
bool try_cpu_morph(const ShaderInfo&,uint32_t,uint32_t,uint32_t){return false;}
void report_cpu_character_fallback(const ShaderInfo&,const char*){++rejections;}
const ProgramLayout&program_layout(const std::vector<const ShaderInfo*>&){static ProgramLayout p;return p;}
VkPipeline compute_pipeline(const ShaderInfo*,const ProgramLayout&){++pipeline_calls;return reinterpret_cast<VkPipeline>(1);}
namespace lazy148{enum {Dispatch};bool on(){return false;}void flush_all(VkCommandBuffer,int){}}
void gather_textures(const std::vector<const ShaderInfo*>&){}void build_sets(VkCommandBuffer,const std::vector<const ShaderInfo*>&,const ProgramLayout&){}
bool native_compute_bind_needed(VkCommandBuffer,VkPipeline){return true;}
void p_vkCmdBindPipeline(VkCommandBuffer,VkPipelineBindPoint,VkPipeline){}void bind_sets(VkCommandBuffer,VkPipelineBindPoint,const ProgramLayout&){}
bool gpu_profile_on(){return false;}void gpu_profile_mark(VkCommandBuffer,const std::string&){}
bool written_indirect(VkCommandBuffer,const uint8_t*){return false;}
void p_vkCmdDispatch(VkCommandBuffer,uint32_t,uint32_t,uint32_t){++gpu_calls;}
void p_vkCmdPipelineBarrier(VkCommandBuffer,VkPipelineStageFlags,VkPipelineStageFlags,VkDependencyFlags,uint32_t,const VkMemoryBarrier*,uint32_t,const VkBufferMemoryBarrier*,uint32_t,const VkImageMemoryBarrier*){}
'''
main=r'''
}
int main(){
 using namespace nx::nvn::replay;
 _putenv_s("NX_NO_COMPUTE","");_putenv_s("NX_CPU_SKIN","0");_putenv_s("CATHERINE_NATIVE_SKIN","1");
 for(const char* hash:{"eb49fe48c6f84ebf","01c7cddd0aab2b5c"})for(bool accept:{false,true})for(unsigned mode:{0u,1u,2u}){
  ShaderInfo shader{hash};g_state.compute_shader=&shader;cpu_calls=gpu_calls=pipeline_calls=rejections=0;cpu_accept=accept;indirect_ready=mode!=2;
  uint32_t groups[3]{1,1,1};Cmd command;command.n=mode?1:0;command.a[0]=reinterpret_cast<uintptr_t>(groups);
  dispatch(VK_NULL_HANDLE,command);
  assert(gpu_calls==0&&pipeline_calls==0);
  assert(cpu_calls==(mode==2?0u:1u));assert(rejections==((!accept||mode==2)?1u:0u));
 }
 ShaderInfo effect{"ordinary-post-processing"};g_state.compute_shader=&effect;gpu_calls=pipeline_calls=0;Cmd command;dispatch(VK_NULL_HANDLE,command);
 assert(gpu_calls==1&&pipeline_calls==1);puts("CPU-only skin dispatch: regular/tangent, success/rejection, direct/indirect, legacy environment overrides and unrelated GPU compute passed");
}
'''
cpp=D/'dispatch.cpp';cpp.write_text(fixture+classifier+dispatch+main)
m=json.loads((R/'Source/build-manifest.json').read_text());recipe=next(u['command']for u in m['units']if u['id']==175)
subprocess.run([m['linker'],'-std=c++20','-O2','-march=x86-64-v2','-mavx','-mno-avx2','-mno-fma','-D_CRT_SECURE_NO_WARNINGS',*[x for x in recipe if x.startswith('-I')],str(cpp),'-o',str(D/'dispatch.exe')],check=True)
subprocess.run([str(D/'dispatch.exe')],check=True)
