from native_bar_test_support import native_bar_existing,copy_native_bar_header
from pathlib import Path
import hashlib,json,re,os
os.environ['CATHERINE_QA_BAR_MSGWINDOW']='0'
M=json.loads((Path(__file__).parent/'fixtures/bar_bridge_callbacks.json').read_text());sha=lambda s:hashlib.sha256(s.strip().encode()).hexdigest()
def materialize_bar(text):
 if "catherine_native_bar_"in text:return native_bar_existing(text)
 m=re.search(r'void f_7000([0-9a-f]+)\(Cpu \*c\)',text)
 if not m or m[1]not in ['083fb0','084650','084720']:return text
 n=m[1];h=sha(text)
 if h in M['accepted']:return text
 assert h in M['original_to_candidate'],('Unknown Bar bridge body',n,h)
 def before(a,b):
  nonlocal text
  assert text.count(a)==1,(n,a);text=text.replace(a,b+'\n'+a)
 if n=='083fb0':before('    x0 = (uint64_t)(0ull | x20);','    catherine_qa_bar_alloc(x19,x20); /* BAR_QA */')
 if n=='084650':
  text=text.replace('    FN_ENTER(0x7000084650ull);','    FN_ENTER(0x7000084650ull);\n    const uint32_t bar_start=catherine_qa_bar_first(c->x[3]); /* BAR_QA */',1)
  a='    { uint64_t ea = x11 + 48; u128 a = LD32(ea), b = LD32(ea + 4); c->v[3] = a; c->v[4] = b; }';assert text.count(a)==1;text=text.replace(a,a+'\n    catherine_qa_bar_alpha(c,c->x[0],c->x[2],(uint32_t)x8-1,x11,VS32(4),VS32(5)); /* BAR_QA */')
  text=text.replace('L_7000084710:;','L_7000084710:;\n    catherine_qa_bar_pack(c,c->x[0],c->x[2],c->x[1],bar_start); /* BAR_QA */',1)
 if n=='084720':
  for target in ['2de7e0','2de6b0']:
   line=next(l for l in text.splitlines()if'f_7000'+target+'(c)'in l);before(line,'    catherine_qa_bar_submit(c,c->x[22],x2,(uint32_t)c->x[20],0x7000'+target+'ull); /* BAR_QA */')
 assert sha(text)==M['original_to_candidate'][h]['new'];return text
def finalize_expected(text):
 # The fixture adds native/QA operations to an old reference. Reinsert only the
 # new Bar observation lines after that explicit expected-body construction.
 m=re.search(r'void f_7000([0-9a-f]+)\(Cpu \*c\)',text)
 if not m or m[1]not in ['083fb0','084650','084720']:return text
 text='\n'.join(l for l in text.split('\n')if '/* BAR_QA */'not in l)
 return materialize_bar(text)
def copy_bar_header(d):
 root=Path(os.environ.get('BAR_TEST_ROOT',Path(__file__).resolve().parents[2]));p=Path(os.environ.get('BAR_QA_PREVIEW_HEADER',root/'Source/native-motion/qa_bar_msgwindow.h'));(d/'qa_bar_msgwindow.h').write_bytes(p.read_bytes());copy_native_bar_header(d)
