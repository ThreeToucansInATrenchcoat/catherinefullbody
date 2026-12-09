from cf_post_test_support import strip_cf_post
from pathlib import Path
import os,json,re,hashlib
F=Path(__file__).parent/'fixtures/native_confessional_qa';M=json.loads((F/'native_cf_bridge_callbacks.json').read_text());sha=lambda s:hashlib.sha256(s.encode()).hexdigest()
def cf_native_input(path):
 path=Path(path);text=path.read_text()
 for unit in('6','8'):
  alt=os.environ.get('NATIVE_CF_TEST_UNIT'+unit)
  if alt and sha(text)==M['units'][unit]['before']:
   path=Path(alt);text=path.read_text();assert sha(text)==M['units'][unit]['candidate'];break
 for n,m in M['callbacks'].items():
  pattern=r'void f_'+n+r'\(Cpu \*c\) \{.*?(?=\nvoid |\Z)';hit=re.search(pattern,text,re.S)
  if hit:assert sha(strip_cf_post(hit[0].strip()))==m['new'],('Unreviewed actual native CF callback',n)
 return path
def copy_cf_native_header(folder):
 root=Path(os.environ.get('BAR_TEST_ROOT',Path(__file__).resolve().parents[2]));header=Path(os.environ.get('NATIVE_CF_PREVIEW_HEADER',root/'Source/native-motion/native_confessional_model_a.h'));(folder/'native_confessional_model_a.h').write_bytes(header.read_bytes());(folder/'native_confessional_model_a_disabled.c').write_bytes((F/'native_confessional_model_a_disabled.c').read_bytes())
