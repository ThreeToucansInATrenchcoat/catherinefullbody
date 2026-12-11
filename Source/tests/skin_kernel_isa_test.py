"""Bounded real ELF audit and actual skin-dispatch guard regression; no game."""
from pathlib import Path
import json, os, re, subprocess, sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'Source/tools'))
from skin_kernel_isa import guarded_skin_kernel

OUT = ROOT/'Build/skin-kernel-isa-test'
OUT.mkdir(parents=True, exist_ok=True)
M = json.loads((ROOT/'Source/build-manifest.json').read_text())
CC = M['compiler'] if os.name == 'nt' else os.environ.get('CC', 'clang')
ELF_COMPARE = '_ZN2nx3nvn6replay12_GLOBAL__N_130compare_cpu_skin_repeat_jointsILb0EEEbPKhRKSt6vectorINS2_10SkinMatrixESaIS7_EEPfPKfjbRNS2_10SkinRejectERjRSt5arrayIjLm4EERmb'
ELF_ADMISSION = '_ZN2nx3nvn6replay12_GLOBAL__N_127run_cpu_skin_avx2_admissionILb0EEEbPKhRKSt6vectorINS2_10SkinMatrixESaIS7_EEPfPKfjbRNS2_10SkinRejectERjRSt5arrayIjLm4EERm'
PE_COMPARE = '??$compare_cpu_skin_repeat_joints@$0A@@?A0x1C060C3E@replay@nvn@nx@@YA_NPEBEAEBV?$vector@USkinMatrix@?A0x1C060C3E@replay@nvn@nx@@V?$allocator@USkinMatrix@?A0x1C060C3E@replay@nvn@nx@@@std@@@std@@PEAMPEBMI_NAEAW4SkinReject@?A0x1C060C3E@012@AEAIAEAV?$array@I$03@4@AEA_K4@Z'
PE_ADMISSION = PE_COMPARE.replace('compare_cpu_skin_repeat_joints', 'run_cpu_skin_avx2_admission')
fma = {'vfmadd231ps': 8, 'vfmadd213ps': 6, 'vfmadd132ps': 1}
mixed = fma | {'vpbroadcastd': 5, 'vinserti128': 1, 'vpand': 1,
               'vpcmpgtd': 1, 'vpshufd': 3, 'vbroadcastsd': 3, 'vbroadcastss': 1}
assert guarded_skin_kernel(ELF_COMPARE, fma)
assert guarded_skin_kernel(ELF_ADMISSION, mixed)
assert guarded_skin_kernel(PE_COMPARE, fma, 'catherine.exe.lto.210-written-candidate.obj')
assert guarded_skin_kernel(PE_ADMISSION, mixed, '210-written-candidate.obj')
for name, counts in [(ELF_COMPARE, mixed), (ELF_ADMISSION, mixed | {'bzhi': 1}),
                     (ELF_COMPARE, {'vfmaddps': 1}), (ELF_COMPARE, {'vaddps': 1}),
                     (ELF_ADMISSION+'extra', mixed), (ELF_ADMISSION.replace('Lb0', 'Lb1'), mixed),
                     (ELF_COMPARE.replace('6replay', '6otherx'), fma), ('unrelated', fma)]:
    assert not guarded_skin_kernel(name, counts), (name, counts)
assert not guarded_skin_kernel(ELF_ADMISSION, mixed, too_new=True)
assert not guarded_skin_kernel(PE_ADMISSION, mixed, '210-written-candidate.obj', too_new=True)
assert not guarded_skin_kernel(PE_COMPARE, fma, '211-something-else.obj')
assert not guarded_skin_kernel('?dtor$0@'+PE_COMPARE, fma, '210-written-candidate.obj')

# Exercise the actual ELF checker on a tiny linked ELF, never execute it.
# Negative controls retain the exact admitted name but add BMI2 or EVEX FMA.
audits = []
for case, name, instructions, expected in (
    ('compare', ELF_COMPARE, 'vfmadd231ps %ymm0, %ymm1, %ymm2', True),
    ('admission', ELF_ADMISSION, 'vpbroadcastd %xmm0, %ymm1; vfmadd213ps %ymm0, %ymm1, %ymm2', True),
    ('wrong-name', 'unguarded_skin_lookalike', 'vfmadd231ps %ymm0, %ymm1, %ymm2', False),
    ('bmi2-leak', ELF_ADMISSION, 'bzhi %rax, %rax, %rax', False),
    ('evex-leak', ELF_COMPARE, 'vfmadd231ps %zmm0, %zmm1, %zmm2', False),
    ('admission-evex-leak', ELF_ADMISSION, 'vfmadd231ps %zmm0, %zmm1, %zmm2', False),
):
    source = OUT/(case+'.c')
    source.write_text('void kernel(void) __asm__("'+name+'");\n'
                      '__attribute__((noinline,used)) void kernel(void){__asm__ volatile("'+instructions+'");}\n'
                      'void _start(void){for(;;){}}\n')
    elf = OUT/(case+'.elf')
    subprocess.run([CC, '--target=x86_64-linux-gnu', '-O2', '-march=x86-64-v2', '-mavx',
                    '-mno-avx2', '-mno-fma', '-nostdlib', '-fuse-ld=lld',
                    '-Wl,--no-dynamic-linker', str(source), '-o', str(elf)], check=True)
    report = OUT/(case+'.json')
    run = subprocess.run([sys.executable, str(ROOT/'Source/tools/cpu_linux_compat_check.py'),
                          str(elf), '--report', str(report)], capture_output=True, text=True)
    assert (run.returncode == 0) == expected, (case, run.stdout, run.stderr)
    audits.append(dict(case=case, passed=True, audit_accepted=expected))

# Compile the actual skin_repeat_joints wrapper and AVX2 availability code.
# Arithmetic kernels are tripwires/counters: this proves branch admission,
# while existing skin_avx2_admission_test covers the real arithmetic.
inc = (ROOT/'Source/imports/timing-audit/pub-native-vertex-range-2026-11-19/skin_repeat_joints.inc').read_text()
availability = inc[:inc.index('namespace skin_repeat_joints {')]
wrapper = inc[inc.index('template<bool Tangent>\n__attribute__((target("avx,fma"))) bool run_cpu_skin_fused('):]
stub = r'''
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <array>
#include "cpu_compute_policy.h"
static unsigned selected, calls[4];
static int repeat_mode;
unsigned catherine_cpu_selected;
void catherine_cpu_kernels(){catherine_cpu_selected=selected;}
int catherine_beta_performance_scene(){return 2;}
namespace skin_repeat_joints {int mode(){return repeat_mode;}}
struct SkinMatrix{};enum class SkinReject{None};using SkinJoints=std::array<unsigned,4>;
#define ARGS const uint8_t*,const std::vector<SkinMatrix>&,float*,const float*,uint32_t,bool,SkinReject&,uint32_t&,SkinJoints&,uint64_t&
template<bool T> bool run_cpu_skin_avx2_admission(ARGS){++calls[0];return true;}
template<bool T> bool compare_cpu_skin_repeat_joints(ARGS,bool avx2=false){++calls[avx2?1:2];return true;}
template<bool T> bool run_cpu_skin_fused_repeated(ARGS){++calls[2];return true;}
template<bool T> bool run_cpu_skin_fused_original(ARGS){++calls[3];return true;}
'''
main = r'''
int main(int argc,char**argv){
 assert(argc==4);selected=std::atoi(argv[1]);int tangent=std::atoi(argv[2]),mode=std::atoi(argv[3]);
 const uint32_t all=(1u<<12)|(1u<<26)|(1u<<27)|(1u<<28);
 assert(catherine_cpu_compute_capable(all,6));
 for(unsigned bit:{12u,26u,27u,28u})assert(!catherine_cpu_compute_capable(all&~(1u<<bit),6));
 for(uint64_t state:{0u,2u,4u})assert(!catherine_cpu_compute_capable(all,state));
 SkinReject reason{};uint32_t element=0;uint64_t canonical=0;SkinJoints joints{};std::vector<SkinMatrix> matrices;
 // Same outer CPU/OS capability predicate; no SIMD arithmetic is invoked here.
 bool ok=tangent?run_cpu_skin_fused<true>(nullptr,matrices,nullptr,nullptr,0,false,reason,element,joints,canonical):run_cpu_skin_fused<false>(nullptr,matrices,nullptr,nullptr,0,false,reason,element,joints,canonical);
 assert(ok);unsigned expected=!tangent&&selected==2&&mode?unsigned(mode==2?1:0):3;
 for(unsigned i=0;i<4;++i)assert(calls[i]==unsigned(i==expected));
}
'''
fixture = OUT/'guard.cpp'
fixture.write_text(stub+availability+wrapper+main)
exe = OUT/('guard.exe' if os.name=='nt' else 'guard')
subprocess.run([M['linker'] if os.name=='nt' else os.environ.get('CXX','clang++'),
                '-std=c++20', '-O2', '-march=x86-64-v2', '-mavx', '-mno-avx2', '-mno-fma',
                '-DCATHERINE_COMPAT_CPU=1', '-DCATHERINE_CPU_DISPATCH=1',
                '-I'+str(ROOT/'Source/native-renderer'), str(fixture), '-o', str(exe)], check=True)
guard_cases = 0
for selected in (1,2):
    for tangent in (0,1):
        for mode in (0,1,2):
            env = dict(os.environ, CATHERINE_SKIN_AVX2_ADMISSION=str(mode), CATHERINE_SKIN_REPEAT_JOINTS='0')
            subprocess.run([str(exe),str(selected),str(tangent),str(mode)],env=env,check=True)
            guard_cases += 1
result = dict(passed=True, real_elf_audits=audits, actual_wrapper_guard_cases=guard_cases,
              scope='Exact ISA/origin classification and actual availability/wrapper branch admission; arithmetic kernels stubbed, no game or physical legacy-CPU claim.')
(OUT/'result.json').write_text(json.dumps(result,indent=2))
print(json.dumps(result))
