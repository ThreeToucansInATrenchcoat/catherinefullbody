from pathlib import Path
import re,json,shutil

def compose(D,S,O):
 for p in S.iterdir():
  if p.is_file()and p.name not in ['cases.cpp','neutral_constants.h'] and p.suffix in ['.c','.cpp','.h','.py','.json']:shutil.copy2(p,O/p.name)
 # Real single-reset production parent/common generated translation unit comes from the shared materializer.
 cpp=(S/'common.cpp').read_text();cpp=cpp.replace('int main(int argc,char**argv)','int retained_shared_main(int argc,char**argv)')
 def replacefn(text,name,body):
  m=re.search(r'(?:static\s+)?void\s+'+re.escape(name)+r'\(Cpu\s*\*\s*\w*\)\s*\{',text)
  if not m:return text+'\n'+body+'\n'
  depth=0
  for j in range(text.index('{',m.start()),len(text)):
   depth+=(text[j]=='{')-(text[j]=='}')
   if not depth:return text[:m.start()]+body+text[j+1:]
  raise AssertionError(name)
 newnames=['1731c0','1763f0','182580','1729a0','175a20','181d30','174e80','179ab0','184180','197220','1bfc90','89540','2e71d0','2af320','2ad730','19cca0','22a650']
 for n in newnames:
  k='7000'+n if len(n)==6 else'70000'+n;cpp=replacefn(cpp,'f_'+k,(D/(n+'.source.c')).read_text())
 cpp=cpp.replace('static bool allow_null_target;','static bool allow_null_target;static unsigned char single_clip_parent[0x80],single_clip_controller[0x70],single_clip_record[0x40],single_feedback[0x100];')
 cpp=replacefn(cpp,'f_70001bfb30','void f_70001bfb30(Cpu*c){action_record(c,0x70001bfb30ull);action_clip=0;ST32((uintptr_t)single_clip_record+4,0);c->x[0]=1;}')
 cpp=replacefn(cpp,'f_70001aab80','void f_70001aab80(Cpu*c){action_record(c,0x70001aab80ull);}')
 # Add actual selected three VT128 dispatcher/130NOOP/138idle/160default routes.
 cases='\n'.join('case 0x'+('7000'+n if len(n)==6 else'70000'+n)+'ull:f_'+('7000'+n if len(n)==6 else'70000'+n)+'(c);return;'for n in ['1729a0','175a20','181d30','174e80','179ab0','184180','197220','1725d0','175670','1816c0'])
 cpp=cpp.replace('switch(c->pc){','switch(c->pc){\n'+cases,1)
 # All unknown remaining attack dispatch branches fail closed if unexpectedly executed.
 needed=set(re.findall(r'\b(f_7000[a-f0-9]+)\(c\)',cpp));defined=set(re.findall(r'void\s+(f_7000[a-f0-9]+)\(Cpu\s*\*',cpp));missing=needed-defined
 for n in sorted(missing):cpp+='\nvoid '+n+'(Cpu*){fputs("UNEXECUTED FAMILY '+n+'\\n",stderr);abort();}\n'
 protos='\n'.join('void '+n+'(Cpu*);'for n in sorted(needed|defined))
 cpp=cpp.replace('#include "simd.h"','#include "simd.h"\n'+protos,1)
 # Complete snapshot includes the additional real Source clip-control storage.
 cpp=cpp.replace('std::make_pair(sdk_view,sizeof sdk_view)','std::make_pair(sdk_view,sizeof sdk_view),std::make_pair(single_clip_parent,sizeof single_clip_parent),std::make_pair(single_clip_controller,sizeof single_clip_controller),std::make_pair(single_clip_record,sizeof single_clip_record),std::make_pair(single_feedback,sizeof single_feedback)')
 # Test-only aliases: installed leaves remain unchanged (no extra reset hook).
 for n in ['1731c0','1763f0','182580']:
  cpp+='\nvoid single_original_'+n+'(Cpu*c){f_7000'+n+'(c);}\nvoid single_candidate_'+n+'(Cpu*c){f_7000'+n+'(c);}\n'
 
 for n in ['1978d0','19a330','19d890','19c010','199650','19a410']:
  cpp=replacefn(cpp,'f_7000'+n,'void f_7000'+n+'(Cpu*c){action_record(c,0x7000'+n+'ull);c->x[0]='+('0xffffffffu' if n=='19d890' else '0')+';}')
 cpp+='\n'+(D/'cases.cpp').read_text();(O/'family.cpp').write_text(cpp)
 # Merge exact frozen readonly numeric windows; duplicate addresses must agree.
 rows={}
 for path in [S/'neutral_constants.h',D/'neutral_constants.h']:
  for a,b in re.findall(r'\{0x([0-9a-f]+)ull,\{([^}]+)\}\}',path.read_text()):
   value=tuple(int(x.strip(),16)for x in b.split(',')if x.strip());key=int(a,16)
   assert key not in rows or rows[key]==value,(hex(key),'constant mismatch');rows[key]=value
 (O/'neutral_constants.h').write_text('struct Constant{uint64_t address;unsigned char bytes[16];};\nstatic const Constant test_constants[]={\n'+''.join('{0x%xull,{%s}},\n'%(a,','.join('0x%02x'%x for x in b))for a,b in sorted(rows.items()))+'};\n')
 
