"""Compare Skip Intro scene entry with the original piano-selection reset."""
from pathlib import Path
import hashlib
import json
import os
import re
import subprocess

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'Build/native-motion/title-skip-intro-test'
OUT.mkdir(parents=True, exist_ok=True)
manifest = json.loads((ROOT / 'Source/build-manifest.json').read_text())
header = ROOT / 'Source/native-motion/title_scene_entry.h'
units = [u for u in manifest['units'] if str(u['source']).replace('\\', '/').endswith('/main19-icon-babel-mouse.c')]
assert len(units) == 1
source = Path(units[0]['source'])
if not source.is_file():
    source = ROOT / ('Source/' + str(source).replace('\\', '/').split('/Source/', 1)[1])
text = source.read_text()
dependency = '/native-motion/title_scene_entry.h'
assert any(str(d).replace('\\', '/').endswith(dependency) for d in units[0]['dependencies'])
call = 'catherine_title_skip_intro_selection(skip_startup_logos, return_from_movie);'


def integration(body):
    start = body.index('void f_700028ff40(Cpu *c) {')
    entry = body[start:body.index('\nvoid f_70002907f0(', start)]
    fast = entry[entry.index('if (return_from_movie || skip_startup_logos) {'):]
    fast = fast[:fast.index('\n    }')]
    assert fast.count(call) == 1 and fast.index(call) < fast.index('goto L_7000290454;')
    assert body.count(call) == 1


integration(text)
try:
    integration(text.replace(call, '', 1))
except AssertionError:
    missing_integration_rejected = True
else:
    raise AssertionError('Missing fast-path call was not detected')

# Use the real, unchanged native reset as the oracle, including pointer loads,
# 16-bit store widths and store order. The helper does not alter guest registers.
native = text.split('L_70002903a8:;', 1)[1].split('    if ((uint32_t)c->x[26]', 1)[0]
assert native.count('ST16') == 2 and '0x9f8ull' in native and '0xa00ull' in native
fixture = r'''
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#define CHECK(c) do { if(!(c)){std::fprintf(stderr,"check failed, line %d: %s\n",__LINE__,#c);std::exit(42);} } while(0)
struct Store {uint64_t address;unsigned width,value;bool operator==(const Store&)const=default;};
static std::array<unsigned char,32> memory;
static std::vector<Store> stores;
static std::vector<uint64_t> reads;
static uint64_t LD64(uint64_t a){reads.push_back(a);CHECK(a==0x7000ccb9f8ull||a==0x7000ccba00ull);return a==0x7000ccb9f8ull?0x1004:0x200c;}
static unsigned offset(uint64_t a){CHECK(a==0x1004||a==0x200c);return a==0x1004?4:12;}
static void ST16(uint64_t a,unsigned v){auto i=offset(a);std::memcpy(memory.data()+i,&v,2);stores.push_back({a,2,v&0xffffu});}
static void ST32(uint64_t a,unsigned v){auto i=offset(a);std::memcpy(memory.data()+i,&v,4);stores.push_back({a,4,v});}
#include "title_scene_entry.h"
struct Cpu {uint64_t x[32];};
static void original_reset(){Cpu cpu{};Cpu*c=&cpu;uint64_t x8=0;
/* ORIGINAL_RESET */
}
int main(){unsigned cases=0;
 for(unsigned value=0;value<=0xffffu;++value)for(int skip:{0,1})for(int movie:{0,1}){
  memory.fill(0xa5);const uint16_t a=value,b=uint16_t(value^0xa55au);
  std::memcpy(memory.data()+4,&a,2);std::memcpy(memory.data()+12,&b,2);
  const auto before=memory;stores.clear();reads.clear();
  catherine_title_skip_intro_selection(skip,movie);
  const auto actual=memory;const auto actual_stores=stores;const auto actual_reads=reads;
  if(skip&&!movie){
   memory=before;stores.clear();reads.clear();original_reset();
   CHECK(actual==memory);CHECK(actual_stores==stores);CHECK(actual_reads==reads);
   uint16_t first=0,second=0;std::memcpy(&first,actual.data()+4,2);std::memcpy(&second,actual.data()+12,2);
   CHECK(first==0xffffu&&second==0xffffu);
  }else{CHECK(actual==before);CHECK(actual_stores.empty());CHECK(actual_reads.empty());}
  ++cases;
 }
 std::printf("{\"passed\":true,\"cases\":%u,\"native_store_ledger_equal\":true,\"movie_continuations_preserved\":true}\n",cases);
}
'''.replace('/* ORIGINAL_RESET */', native)
original = header.read_text()
(OUT / header.name).write_text(original)
compiler = manifest['compiler'] if os.name == 'nt' else os.environ.get('CXX', 'clang++')


def run(name, code, success):
    cpp = OUT / (name + '.cpp')
    exe = OUT / (name + ('.exe' if os.name == 'nt' else ''))
    cpp.write_text(code)
    built = subprocess.run([compiler, '-std=c++20', '-O2', str(cpp), '-o', str(exe)], capture_output=True, text=True)
    (OUT / (name + '-compile.log')).write_text(built.stdout + built.stderr)
    assert built.returncode == 0, built.stderr[-3000:]
    result = subprocess.run([str(exe)], capture_output=True, text=True)
    (OUT / (name + '-run.log')).write_text(result.stdout + result.stderr)
    assert (result.returncode == 0) == success, (name, result.returncode, result.stdout, result.stderr)
    return result


accepted = json.loads(run('accepted', fixture, True).stdout)
mutants = {
    'missing_reset': original.replace('if (!skip_startup_logos || return_from_movie) return;', 'return;'),
    'destroys_movie_continuation': original.replace(' || return_from_movie', ''),
    'resets_unskipped_entry': original.replace('!skip_startup_logos || ', ''),
    'wrong_second_slot': original.replace('0x7000ccba00ull', '0x7000ccb9f8ull'),
    'wrong_store_width': original.replace('ST16(', 'ST32('),
}
negative = []
for name, body in mutants.items():
    assert body != original
    (OUT / (name + '.h')).write_text(body)
    result = run(name, fixture.replace('"title_scene_entry.h"', '"' + name + '.h"'), False)
    negative.append(dict(name=name, rejected=True, exit_code=result.returncode))
report = dict(passed=True, accepted=accepted, missing_integration_rejected=missing_integration_rejected,
              negative_controls=negative, inputs={str(p.resolve().relative_to(ROOT)): hashlib.sha256(p.read_bytes()).hexdigest() for p in (source, header)},
              scope='All 16-bit retained selections and both entry flags. Exact guest-memory, read and store-width/order equivalence with the original L2903a8 reset. No writes on movie continuations or the unskipped path. No GPU or live-camera claim.')
(OUT / 'result.json').write_text(json.dumps(report, indent=2))
print(json.dumps(report, indent=2))
