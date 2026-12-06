"""Index the native field help/name UTF-16 tables without emitting game text."""
from pathlib import Path
import json,struct
import game_assets as g
from generate_live_language_index import digest
R=Path(__file__).resolve().parents[2]
from russian_language_sources import readers
sources=readers()
assets=[];tables=[]
for slot,language in enumerate('EFGISE'):
 layer=int(slot==5);g.f=sources[layer]
 r=next(r for r in g.cpk_entries('data/Keyfree.cpk')if r['path']==('russian/' if layer else '')+f'keyfree/database/{language}_database.pac')
 d=g.read_entry(r);assets.append((r['offset'],r['size'],r['unpacked'],layer));texts={}
 for name in [b'KF/dbHelpText.ex2b',b'KF/dbUIActWinTargetName.ex2b']:
  a=d.index(name)+256;assert d[a:a+4]==b'EX2B';size=struct.unpack_from('<I',d,a+4)[0]
  if layer:size=len(d)-a
  base=a+64+struct.unpack_from('<I',d,a+64)[0]+20;n=struct.unpack_from('<I',d,a+72)[0]
  assert 0<n<=256 and base+4*n<=a+size
  for i in range(n):
   p=base+4*i+struct.unpack_from('<I',d,base+4*i)[0];end=p
   assert base+4*n<=p<a+size
   while end+2<=a+size and d[end:end+2]!=b'\0\0':end+=2
   assert end+2<=a+size
   texts[(name,i)]=(p,d[p:end+2])
 tables.append(texts)
assert all(set(t)==set(tables[0])for t in tables)
rows=[];keys={};ambiguous=set()
for name in tables[0]:
 row=[t[name]for t in tables];targets=tuple(x[1]for x in row);i=len(rows);rows.append(row)
 for offset,raw in row:
  key=(digest(raw),len(raw)//2)
  if key in keys and tuple(x[1]for x in rows[keys[key]])!=targets:ambiguous.add(key)
  else:keys[key]=i
out=['// Native UTF-16 table identities/offsets only; text remains in assets.pak.','#pragma once','static const CatherineLanguageAsset catherine_raw_assets[] = {']
out+=['{%dull,%du,%du,%du},'%r for r in assets];out+=['};','static const CatherineLanguageText catherine_raw_texts[] = {']
for row in rows:out.append('{{0,1,2,3,4,5},{'+','.join(str(x[0])for x in row)+'},{'+','.join(str(len(x[1])//2)for x in row)+'}},')
out+=['};','static const CatherineLanguageKey catherine_raw_keys[] = {']
out+=['{0x%016xull,%du,%du,0},'%(h,r,n)for (h,n),r in sorted(keys.items())if(h,n)not in ambiguous];out+=['};','']
(R/'Source/imports/base/guest-timing/include/pc_language_raw_index.h').write_text('\n'.join(out),encoding='utf-8')
print(json.dumps(dict(rows=len(rows),keys=len(keys)-len(ambiguous),ambiguous=len(ambiguous))))
