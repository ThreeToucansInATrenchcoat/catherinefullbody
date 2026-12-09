from pathlib import Path
import json,re,hashlib
META=json.loads((Path(__file__).parent/'fixtures/native_bar_msgwindow_callbacks.json').read_text())
sha=lambda s:hashlib.sha256(s.strip().encode()).hexdigest()
def strip_bar(text):
 if 'catherine_qa_bar_'not in text:return text
 m=re.search(r'void f_7000([0-9a-f]+)\(Cpu \*c\)',text);assert m,'Unknown Bar observer callback';n=m[1];assert n in META['insertions'],('Unknown Bar observer callback',n)
 assert sha(text)==META['candidate'][n],('Unknown Bar observer body',n)
 for old,new in META['qa_replacements'][n]:
  assert text.splitlines().count(old)==1,(n,old)
  text=text.replace(old+'\n',new+'\n'if new else '',1)
 assert sha(text)==META['original'][n],('Unreviewed QA-stripped callback',n)
 return text
def materialize(text,n,preview):
 if sha(text)==META['candidate'][n]:return text
 assert preview and sha(text)==META['original'][n],('Unreviewed/uninstalled current Bar callback',n)
 lines=(text.strip()+'\n').splitlines(True)
 for op in reversed(META['native_ops'][n]):lines[op['start']:op['end']]=[op['text']]
 out=''.join(lines).strip();assert sha(out)==META['candidate'][n];assert sha(strip_bar(out+'\n'))==META['original'][n]
 return out
