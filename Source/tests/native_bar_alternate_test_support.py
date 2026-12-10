"""Exact alternate callback validation view + real disabled compiled bridge.
Only the reviewed six callback inverse is permitted. All prior hooks remain.
"""
from pathlib import Path
import hashlib,json,re
M=json.loads((Path(__file__).parent/'fixtures/native_bar_alternate_bridge.json').read_text());sha=lambda x:hashlib.sha256(x.strip().encode()).hexdigest()
def legacy_function(body):
 m=re.search(r'void f_7000([0-9a-f]+)\(Cpu \*c\)',body)
 if not m or m[1]not in M:
  assert 'catherine_native_bar_alt_'not in body,'Unknown alternate callback'
  return body
 d=M[m[1]];h=sha(body)
 if h==d['original']:return body
 if h!=d['candidate']:
  prior=[v for v in d.get('accepted_prior_revisions',[])if h==v['candidate']];assert len(prior)==1,('Unreviewed alternate callback',m[1],h);d=prior[0]
 lines=body.strip().splitlines(True)
 for op in reversed(d['operations']):
  assert ''.join(lines[op['new_start']:op['new_end']])==op['new'];lines[op['new_start']:op['new_end']]=op['old'].splitlines(True)
 out=''.join(lines);assert sha(out)==d['original'];return out
class LegacyPath(type(Path())):
 def read_text(self,*args,**kw):
  t=super().read_text(*args,**kw)
  if not any('void f_7000'+n+'(Cpu *c)'in t for n in M):return t
  matches=list(re.finditer(r'^void f_7000[0-9a-f]+\(Cpu \*c\) \{.*?(?=\nvoid |\Z)',t,re.M|re.S))
  for m in reversed(matches):
   raw=m[0];base=raw.rstrip();tail=raw[len(base):];out=legacy_function(base)
   if out!=base:t=t[:m.start()]+out+tail+t[m.end():]
  return t

def legacy_path(path):return LegacyPath(path)
PROTOS='#include "cpu.h"\n#ifdef __cplusplus\nextern "C" {\n#endif\nvoid catherine_native_bar_alt_begin(const Cpu*,uint64_t);\nunsigned catherine_native_bar_alt_step(unsigned);\nvoid catherine_native_bar_alt_scalar(uint32_t,uint32_t,unsigned);\nvoid catherine_native_bar_alt_creator(uint64_t);\nvoid catherine_native_bar_alt_end(void);\nvoid catherine_native_bar_alt_retire(void);\nvoid catherine_native_bar_alt_alloc(uint64_t,uint64_t);\nvoid catherine_native_bar_alt_tag(uint64_t,uint64_t,uint64_t,const uint32_t*);\nuint32_t catherine_native_bar_alt_bits(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t,uint32_t,uint32_t,uint32_t);\n#ifdef __cplusplus\n}\n#endif\n'
def compile_bridge(code):
 """Restore actual six-hook semantics to generated candidate callbacks only."""
 matches=list(re.finditer(r'\bvoid\s+([A-Za-z_][A-Za-z_0-9]*)\(Cpu \*c\)\s*\{',code));count=0
 for m in reversed(matches):
  name=m[1]
  if any(x in name.lower()for x in('original','_old','old_','baseline','reference','_orig')):continue
  depth=0;end=None
  for i in range(code.index('{',m.start()),len(code)):
   depth+=(code[i]=='{')-(code[i]=='}')
   if depth==0:end=i+1;break
  assert end;body=code[m.start():end];mark=re.search(r'FN_ENTER\(0x7000([0-9a-f]+)ull\);',body)
  if not mark or mark[1]not in M:continue
  n=mark[1]
  assert 'catherine_native_bar_alt_'not in body,('Already bridged',name)
  anchor=mark[0];extra=''
  if n=='06c670':
   extra='\n    catherine_native_bar_alt_begin(c,c->x[0]);'
   body=body.replace('const unsigned backdrop_tick =','const unsigned alt_fallback_step =',1)
   body=body.replace('const unsigned alt_fallback_step = !lounge_slot || !LD64(lounge_slot) ||','const unsigned alt_no_lounge = !lounge_slot || !LD64(lounge_slot);\n    const unsigned alt_fallback_step = alt_no_lounge ||')
   anchor2='(LD8(0x7000d06360ull) & 1u) || catherine_timing_tick();';assert body.count(anchor2)==1,(name,'gate');body=body.replace(anchor2,anchor2+'\n    const unsigned backdrop_tick=catherine_native_bar_alt_step(alt_fallback_step);')
   for base in ['x9','x10']:
    target='{ uint64_t ea = '+base+' + 0x14ull; ST32(ea, (uint32_t)x8); }';assert body.count(target)==2,(name,'scalar');body=body.replace(target,target+'\n    catherine_native_bar_alt_scalar((uint32_t)x8,backdrop_tick,alt_no_lounge);')
   body=body.replace('c->sp = sp_; return;','c->sp = sp_; catherine_native_bar_alt_end(); return;')
  elif n=='06c810':extra='\n    catherine_native_bar_alt_retire();'
  elif n=='07b490':extra='\n    catherine_native_bar_alt_creator(c->x[30]);'
  elif n=='07b4b0':
   extra='\n    const uint64_t alt_caller=c->x[30];const uint32_t alt_word=(uint32_t)c->x[0];'
   # Identical post-source creator boundary, independent of other tested observers.
   native_tag='    catherine_native_load_icon_tag(c->x[20],c->x[21],native_load_icon_caller);'
   if native_tag in body:pos=body.index(native_tag);lineend=body.index('\n',pos)
   else:pos=body.index('f_7000084350(c);');lineend=body.index('\n',pos)
   body=body[:lineend]+'\n    {const uint32_t w[4]={alt_word,alt_word,alt_word,alt_word};catherine_native_bar_alt_tag(c->x[20],c->x[21],alt_caller,w);}'+body[lineend:]
  elif n=='083fb0':
   a='    x0 = (uint64_t)(0ull | x20);';assert body.count(a)==1,(name,'alloc');body=body.replace(a,'    catherine_native_bar_alt_alloc(x19,x20);\n'+a)
  elif n=='084560':
   factor='native_icon_opacity'if'native_icon_opacity'in body else'alt_factor'
   if factor=='alt_factor':
    extra='\n    uint32_t alt_factor=0;'
    a='{ uint64_t ea = c->x[0] + 0x50ull; c->v[1] = LD32(ea); }';assert body.count(a)==1,(name,'factor');body=body.replace(a,a+'\n    alt_factor=VS32(1);')
   pattern=r'(\{ uint64_t ea = x13 \+ 0xcull; ST32\(ea, )(.*)(\); \})';q=re.search(pattern,body);assert q,(name,'pack');body=body[:q.start()]+q[1]+'catherine_native_bar_alt_bits(c,c->x[0],c->x[2],(uint32_t)c->x[8]-1,x12,VS32(4),'+factor+','+q[2]+')'+q[3]+body[q.end():]
  body=body.replace(anchor,anchor+extra,1);code=code[:m.start()]+body+code[end:];count+=1
 return PROTOS+code

def copy_bridge(folder,root):
 folder=Path(folder);root=Path(root);(folder/'native_bar_alt.h').write_bytes((root/'Source/native-motion/native_bar_alt.h').read_bytes());(folder/'native_bar_alt_disabled.c').write_bytes((Path(__file__).parent/'fixtures/native_bar_alt_disabled.c').read_bytes())
