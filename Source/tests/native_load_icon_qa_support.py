from bar_test_support import materialize_bar
from pathlib import Path
import json,hashlib,re
META=json.loads((Path(__file__).parent/'fixtures/native_load_icon_qa_callbacks.json').read_text())
sha=lambda s:hashlib.sha256(s.strip().encode()).hexdigest()
def remove(text,n,kind='insertions'):
 counts={}
 for op in META[kind][n]:
  for line in op['text'].splitlines():counts[line]=counts.get(line,0)+1
 for line,count in counts.items():assert text.splitlines().count(line)==count,(n,line)
 for op in reversed(META[kind][n]):
  for line in op['text'].splitlines():
   text=text.replace(line+'\n','',1)
 assert sha(text)in(META['original'][n],META.get('native_original',{}).get(n)),('Unreviewed baseline',n)
 return text
def strip_load_icon(text):
 markers=('catherine_qa_load_icon_','qa_load_icon_start','qa_load_icon_caller')
 if not any(marker in text for marker in markers):return text
 text=materialize_bar(text)
 match=re.search(r'void f_7000([0-9a-f]+)\(Cpu \*c\)',text)
 assert match,'Unknown observer callback'
 n=match[1]
 assert n in META['insertions'],('Unexpected observer callback',n)
 return remove(text,n)
def add_load_icon(text,n):
 assert sha(text)==META['original'][n]
 lines=text.splitlines(True)
 for op in reversed(META['insertions'][n]):lines[op['line']:op['line']]=[op['text']]
 out=''.join(lines);assert sha(out)==META['candidate'][n];return out
def candidate(actual,n,preview):
 if preview and sha(actual)==META['prior'][n]:actual=add_load_icon(remove(actual+'\n',n,'prior_insertions'),n)
 elif preview and sha(actual)==META['original'][n]:actual=add_load_icon(actual+'\n',n)
 assert sha(actual)in(META['candidate'][n],META.get('native_candidate',{}).get(n)),('Unreviewed current callback',n)
 assert sha(strip_load_icon(actual+'\n'))in(META['original'][n],META.get('native_original',{}).get(n))
 return actual
