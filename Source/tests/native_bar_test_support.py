from native_bar_alternate_test_support import legacy_path,copy_bridge
"""Exact additive native-bar runtime bridges; no runtime API stripping/stubs."""
from pathlib import Path
import hashlib,json,os,re
F=Path(__file__).parent/'fixtures';M=json.loads((F/'native_bar_bridge_callbacks.json').read_text());sha=lambda s:hashlib.sha256(s.strip().encode()).hexdigest()

def native_bar_expected(text):
    match=re.search(r'void f_7000([0-9a-f]+)\(Cpu \*c\)',text)
    if not match or match[1]not in M['callbacks'] or not M['callbacks'][match[1]]:return text
    n=match[1];h=sha(text)
    if h in M['accepted']:return text
    assert h in M['old'],('Unreviewed native-bar bridge input',n,h)
    for old,new in M['callbacks'][n]:
        assert text.count(old)==1,(n,old);text=text.replace(old,new)
    assert sha(text)==M['old'][h],('Native-bar operation drift',n)
    return text

def native_bar_existing(text):
    assert sha(text)in M['accepted'],('Unreviewed existing native-bar callback',sha(text))
    return text

def native_bar_input(path):
    """Preview redirects only the exact pinned unit6; installed use returns it."""
    path=Path(path)
    alt=os.environ.get('NATIVE_BAR_TEST_UNIT6')
    if alt and hashlib.sha256(path.read_bytes()).hexdigest()==M['unit6_original_sha256']:
        path=Path(alt);assert hashlib.sha256(path.read_bytes()).hexdigest()==M['unit6_candidate_sha256']
    path=legacy_path(path)
    text=path.read_text()
    if all('void f_7000'+n+'(Cpu *c) {'in text for n in M['current']):
        for n,want in M['current'].items():
            body=re.search(r'void f_7000'+n+r'\(Cpu \*c\) \{.*?(?=\nvoid |\Z)',text,re.S)
            assert body and sha(body[0])==want,('Unreviewed actual native-bar source callback',n)
    return path

def copy_native_bar_header(folder):
    root=Path(os.environ.get('BAR_TEST_ROOT',Path(__file__).resolve().parents[2]));header=Path(os.environ.get('NATIVE_BAR_PREVIEW_HEADER',root/'Source/native-motion/native_bar_mode0.h'))
    copy_bridge(folder,root)
    (folder/'native_bar_mode0.h').write_bytes(header.read_bytes())
    (folder/'native_bar_mode0_disabled.c').write_bytes((F/'native_bar_mode0_disabled.c').read_bytes())
