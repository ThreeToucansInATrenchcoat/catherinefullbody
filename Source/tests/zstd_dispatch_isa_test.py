"""Bounded independent-feature, decoder and exact ISA-admission regression."""
from pathlib import Path
import json
import os
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
OUT = (ROOT / 'Build/zstd-dispatch-isa-test').resolve()
OUT.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(ROOT / 'Source/tools'))
from asset_decoder_isa import ZSTD_ELF_KERNELS, ZSTD_TARGET_INSTRUCTIONS, guarded_asset_kernel

assert len(ZSTD_ELF_KERNELS) == 11
for kernel in ZSTD_ELF_KERNELS:
    for mnemonic in ZSTD_TARGET_INSTRUCTIONS:
        assert guarded_asset_kernel(kernel, {mnemonic: 1})
    for mnemonic in ('vfmadd132ps', 'vpbroadcastd', 'vpclmulqdq', 'vmovdqu64', 'vaddps'):
        assert not guarded_asset_kernel(kernel, {mnemonic: 1})
        assert not guarded_asset_kernel(kernel, {'shrx': 1, mnemonic: 1})
    assert not guarded_asset_kernel(kernel, {'shrx': 1}, '259-asset_pak.obj')
    assert not guarded_asset_kernel(kernel + '.clone', {'shrx': 1})
    assert not guarded_asset_kernel(kernel, {})
for kernel in ('ZSTD_decompress', 'ZSTD_decompressSequences_bmi2', 'HUF_decompress4X2_usingDTable_internal_fast',
               '_ZL11unknown_bmi2v', '_ZL29ZSTD_decompressSequences_defaultP11ZSTD_DCtx_sPvmPKvmi17ZSTD_longOffset_e'):
    assert not guarded_asset_kernel(kernel, {'lzcnt': 1})
assert guarded_asset_kernel('deflate_decompress_bmi2', {'bzhi': 1}, '266-libdeflate-lib-deflate_decompress.obj')
assert not guarded_asset_kernel('deflate_decompress_bmi2', {'bzhi': 1}, '259-asset_pak.obj')

source = ROOT / 'Source/imports/base/third_party/zstd/zstddeclib.c'
text = source.read_text()
start = text.index('MEM_STATIC int ZSTD_cpuSupportsBmi2(void)')
brace = text.index('{', start)
depth = 1
end = brace + 1
while depth:
    depth += (text[end] == '{') - (text[end] == '}')
    end += 1
predicate = text[start:end]
assert 'dctx->bmi2 = ZSTD_cpuSupportsBmi2();' in text

windows = os.name == 'nt'
manifest = json.loads((ROOT / 'Source/build-manifest.json').read_text())
compiler = manifest['linker'] if windows else os.environ.get('CXX', 'clang++')
flags = ['-std=c++20', '-O2', '-march=x86-64-v2', '-mavx', '-mno-avx2', '-mno-fma']
if windows:
    flags += ['--target=x86_64-pc-windows-msvc', '-fms-runtime-lib=static', '-D_CRT_SECURE_NO_WARNINGS']

prefix = r'''
#include <cassert>
#include <cstdio>
#ifndef __GNUC__
#define __GNUC__ 4
#endif
#ifndef __x86_64__
#define __x86_64__ 1
#endif
#define MEM_STATIC static
struct ZSTD_cpuid_t { unsigned f7b; };
static unsigned features, calls;
static bool leaf_available;
static ZSTD_cpuid_t ZSTD_cpuid(){return {((features & 1) ? 1u << 3 : 0) | ((features & 2) ? 1u << 8 : 0)};}
static int ZSTD_cpuid_bmi1(ZSTD_cpuid_t c){return (c.f7b >> 3) & 1;}
static int ZSTD_cpuid_bmi2(ZSTD_cpuid_t c){return (c.f7b >> 8) & 1;}
static int __get_cpuid(unsigned leaf,unsigned* a,unsigned* b,unsigned* c,unsigned* d){
    assert(leaf==0x80000001U);++calls;*a=*b=*d=0;*c=(features&4)?1u<<5:0;return leaf_available;
}
'''
suffix = r'''
int main(){
    unsigned cases=0;
    for(features=0;features<8;++features)for(unsigned available=0;available<2;++available){
        leaf_available=available;calls=0;
        if(bool(ZSTD_cpuSupportsBmi2())!=(features==7 && available))return 1;
        if(calls!=unsigned((features&3)==3))return 2;++cases;
    }
    printf("%u independent-feature/leaf cases\n",cases);
}
'''

def compile_run(name, body, success=True):
    cpp = OUT / (name + '.cpp')
    exe = OUT / (name + ('.exe' if windows else ''))
    cpp.write_text(prefix + body + suffix)
    subprocess.run([compiler, *flags, str(cpp), '-o', str(exe)], check=True)
    run = subprocess.run([str(exe)], capture_output=True, text=True)
    (OUT / (name + '.log')).write_text(run.stdout + run.stderr)
    assert (run.returncode == 0) == success, (name, run.returncode, run.stdout, run.stderr)
    return run.stdout.strip()

positive = compile_run('predicate', predicate)
mutants = {
    'missing_lzcnt': predicate.replace('&& (ecx & (1U << 5)) != 0', ''),
    'wrong_lzcnt_bit': predicate.replace('(1U << 5)', '(1U << 6)'),
    'missing_bmi1': predicate.replace('ZSTD_cpuid_bmi1(cpuid) && ', ''),
    'missing_bmi2': predicate.replace('&& ZSTD_cpuid_bmi2(cpuid)', ''),
    'ignored_leaf_availability': predicate.replace('__get_cpuid(0x80000001U, &eax, &ebx, &ecx, &edx)', '(__get_cpuid(0x80000001U, &eax, &ebx, &ecx, &edx), 1)'),
}
for name, body in mutants.items():
    assert body != predicate
    compile_run(name, body, False)

# Standard Zstd frames generated from synthetic repeated text and a tiny LCG
# alphabet. They cover sequence/Huffman decoding plus an empty frame; no game
# file, translation payload, keys or compressor dependency enters this test.
sequence = bytes.fromhex('28b52ffd60b035e50000a06e61746976652d7a7374642d666978747572653a010032edf19309')
huffman = bytes.fromhex(
    '28b52ffd6000038d0c0096961e06f03929c9173d1c001b001b006a5df09f3b133012362150586334640089a1c03240907d88009f3a220342ade47e0adeb4e14c2ee532473c88ad062558584edaa3e1050f668494d80ce28d9ae88908358f3b625311c19d49961ec9dde4832c3105681004959cb431c5237a371679e987229cf24e30349378c804809ba8a12d65345b5050a8b4672002428c816c0f10d0761e8bac6644316056a9e0345f875a2a22736d7886272eb5948b3156c0b85a7423591c986dbc01de223b80e24adf1c8db58f7b4e979f5c9c8fdc21e498d1865453195d2916ed89612471aa4e4131cca78d4d6b311610d10ceb56a184b69f889107ad2e274ef1bd519b1f365c7e38e4dccd0ab320517cea9c4214e95de391386665efd36af790f7da79ab4db97f87cc422c5b5d273c7ccac716fbabc6759cec3958a0f1cf27b02d8e59c3c51a510b63a15b4ab3d06b79940dca885633d96684a90a8ac5b04677268d06f045f31c5ea24c51e39928dc3fd68c1c985e14bc84b4dd89585fa4f1b0a1454d9b2aaf45f25efd9b92bbe90755683d46f10744f22a')
state = 1
raw_huffman = bytearray()
for i in range(1024):
    state = (1103515245 * state + 12345) & 0x7fffffff
    raw_huffman.append(97 + ((state >> 24) % 5))
streams = [(sequence, b'native-zstd-fixture:' * 700), (huffman, bytes(raw_huffman)), (bytes.fromhex('28b52ffd2000010000'), b'')]
fixture = OUT / 'streams.bin'
fixture.write_bytes(struct.pack('<I', len(streams)) + b''.join(struct.pack('<II', len(encoded), len(raw)) + encoded + raw for encoded, raw in streams))
exe = OUT / ('decoder.exe' if windows else 'decoder')
subprocess.run([compiler, *flags, '-finstrument-functions', str(ROOT / 'Source/tests/fixtures/zstd_dispatch.cpp'), '-o', str(exe)], check=True)
run = subprocess.run([str(exe), str(fixture)], capture_output=True, text=True, check=True)
decoder = json.loads(run.stdout)
report = dict(passed=True, kernels=len(ZSTD_ELF_KERNELS), predicate=positive, negative_controls=list(mutants), decoder=decoder)
(OUT / 'result.json').write_text(json.dumps(report, indent=2))
print(json.dumps(report, indent=2))
