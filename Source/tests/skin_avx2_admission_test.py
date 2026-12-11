"""Compare AVX2 admission to original skin arithmetic, rejects and preserved bytes."""
from pathlib import Path
import ast,json,subprocess
ROOT=Path(__file__).resolve().parents[2]
base=ast.parse((ROOT/'Source/tests/cpu_compute_fallback_test.py').read_text())
def constant(name):return ast.literal_eval(next(n.value for n in base.body if isinstance(n,ast.Assign)and any(isinstance(t,ast.Name)and t.id==name for t in n.targets)))
prefix=constant('prefix');main=constant('main').replace('run_cpu_skin_fused_original<','run_cpu_skin_avx2_admission<')
s=(ROOT/'Source/native-renderer/nvn_written_sheep.cpp').read_text();r=ROOT/'Source/imports/timing-audit/pub-native-vertex-range-2026-11-19'
extra=s[s.index('bool bounded_skin_floats('):s.index('\nusing SkinJoints')];enum=s[s.index('enum class SkinReject {'):s.index('constexpr const char* kSkinRejectNames')];morph=s[s.index('__attribute__((target("avx,fma"))) void run_cpu_morph'):s.index('\nstruct CpuShaderSignature')];validator=s[s.index('bool valid_skin_inputs('):s.index('\nstruct SkinMatrix')]
fused=(r/'nvn_skin_fused.inc').read_text().split('#include "skin_repeat_joints.inc"')[0]
checks=r'''
static uint32_t state=95173;static uint32_t rng(){state^=state<<13;state^=state>>17;return state^=state<<5;}
static unsigned compared=0;
template<bool Tangent>static void agreement(){
 const unsigned in=Tangent?20:16,out=Tangent?12:8,at=Tangent?12:8;
 const uint32_t edge[]={0,0x80000000,1,0x80000001,0x4e800000,0x4e800001,0xce800000,0x7f800000,0xff800000,0xffc00000,0x7fc00000,0x7f800001,0xffffffff};
 for(unsigned count:{0u,1u,3u,17u,65u,513u})for(unsigned iteration=0;iteration<128;++iteration){
  unsigned bones=iteration%31==0?0:8;std::vector<float>raw(bones*16,.125f);std::vector<SkinMatrix>matrices;uint32_t ignored=0;assert(transpose_skin_palette((uint8_t*)raw.data(),bones,matrices,ignored));
  std::vector<uint32_t>source(count*in),prior(count*out+16),a,b;
  for(auto&v:source)v=bits(float(int(rng()%1000)-500)/128.f);for(auto&v:prior)v=rng();
  for(unsigned i=0;i<count;++i){source[i*in+3]=bits(1.f);for(unsigned j=0;j<4;++j)source[i*in+at+4+j]=rng()%8;}
  if(count){auto*p=source.data()+(count/2)*in;unsigned lane=iteration%(at+4);p[lane]=edge[iteration%13];if(iteration%7==0)p[at+4]=iteration%2?0xffffffff:9;
   if(iteration%11==0){for(unsigned j=0;j<3;++j)p[(Tangent?8:0)+j]=0xffc00000;p[3]=bits(1.f);}
   if(iteration%5==0)p[7]=rng();}
  a=prior;b=prior;SkinReject ra{},rb{};uint32_t ea=99,eb=99;SkinJoints ja{},jb{};uint64_t ca=7,cb=7;bool allow=iteration%2;
  unsigned csr=_MM_MASK_MASK|((iteration%4)<<13)|(iteration%3?_MM_FLUSH_ZERO_ON:0)|(iteration%3?_MM_DENORMALS_ZERO_ON:0);_mm_setcsr(csr);
  bool va=run_cpu_skin_fused_original<Tangent>((uint8_t*)source.data(),matrices,(float*)a.data(),(float*)prior.data(),count,allow,ra,ea,ja,ca);assert(_mm_getcsr()==csr);
  bool vb=run_cpu_skin_avx2_admission<Tangent>((uint8_t*)source.data(),matrices,(float*)b.data(),(float*)prior.data(),count,allow,rb,eb,jb,cb);assert(_mm_getcsr()==csr);
  assert(va==vb&&ra==rb&&ea==eb&&ca==cb&&a==b);if(!va&&ra==SkinReject::JointIndex)assert(ja==jb);++compared;
 }
}
'''
main=main.replace('int main(int argc,char**argv){',checks+'\nint main(int argc,char**argv){\n if(!IsProcessorFeaturePresent(PF_AVX2_INSTRUCTIONS_AVAILABLE))return 77;')
main=main.replace('arithmetic();canonical_cases();puts(', 'arithmetic();canonical_cases();agreement<false>();agreement<true>();printf("PASS %u original/AVX2 output and rejection comparisons, tails, canonical/NaN/infinite inputs, normal-W exclusions and MXCSR\\n",compared);puts(')
OUT=ROOT/'Build/native-motion/avx2-admission-test';OUT.mkdir(parents=True,exist_ok=True)
f=OUT/'check.cpp';f.write_text(prefix+extra+enum+morph+fused+validator+main)
compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['linker']
for profile,flags in [('automatic',['-DCATHERINE_COMPAT_CPU=1','-DCATHERINE_CPU_DISPATCH=1']),('standard',[])]:
 exe=OUT/(profile+'.exe');subprocess.run([compiler,'-std=c++20','-O2','-march=x86-64-v2','-mavx','-mno-avx2','-mno-fma','-ffp-contract=off','-D_CRT_SECURE_NO_WARNINGS','-I'+str(ROOT/'Source/native-renderer'),*flags,str(f),'-o',str(exe)],check=True)
 subprocess.run([str(exe),'0'],check=True)
