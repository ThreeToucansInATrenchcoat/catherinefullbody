"""Strict reviewed callback materialization; retain and execute real new calls."""
from pathlib import Path
import hashlib,json,os,re
F=Path(__file__).parent/'fixtures'
M=json.loads((F/'native_gauge_bridge_callbacks.json').read_text())
sha=lambda s:hashlib.sha256(s.strip().encode()).hexdigest()
for n,v in M.items():
 assert sha(v['original'])==v['original_sha256']and sha(v['candidate'])==v['candidate_sha256'],('Gauge metadata text/hash drift',n)
 assert re.findall(r'\bf_7000[a-f0-9]+\(c\)',v['original'])==re.findall(r'\bf_7000[a-f0-9]+\(c\)',v['candidate']),('Gauge original guest call deletion',n)
 assert v['original'].count('musttail')==v['candidate'].count('musttail'),('Gauge tail deletion',n)
def materialize_native_gauge(text):
 m=re.match(r'\s*void f_(7000[0-9a-f]+)\(Cpu \*c\)',text)
 if not m or m[1]not in M:
  assert not re.search(r'catherine_native_gauge_\w+\(',text),'Unknown gauge callback insertion'
  return text
 v=M[m[1]];h=sha(text)
 assert h in(v['original_sha256'],v['candidate_sha256']),('Unreviewed gauge callback',m[1],h)
 if h==v['candidate_sha256']:return text
 assert re.findall(r'\bf_7000[a-f0-9]+\(c\)',v['original'])==re.findall(r'\bf_7000[a-f0-9]+\(c\)',v['candidate'])
 return v['candidate']
def disabled_include(root):
 header=Path(os.environ.get('CATHERINE_GAUGE_TEST_HEADER',str(Path(root)/'Source/native-motion/native_gauge_curve.h'))).resolve()
 assert header.is_file(),('real gauge header missing',header)
 return '\n#define CATHERINE_GAUGE_TEST_HEADER "'+header.as_posix()+'"\n#include "'+(F/'native_gauge_disabled.c').resolve().as_posix()+'"\n'
