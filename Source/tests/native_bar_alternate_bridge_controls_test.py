"""Exact Source callback inverse/compiled bridge acceptance and refusal controls."""
from pathlib import Path
import argparse,importlib.util,json,hashlib
from native_bar_alternate_test_support import M,sha,legacy_function,compile_bridge,PROTOS
A=argparse.ArgumentParser();A.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2]);A.add_argument('--output-root',type=Path);a=A.parse_args();r=a.root.resolve();sp=importlib.util.spec_from_file_location('source_extract',r/'Source/tests/fixtures/native_rotation_extract.py');e=importlib.util.module_from_spec(sp);sp.loader.exec_module(e);cat=e.catalog();checks=[]
for n,m in M.items():
 path,text=cat['7000'+n];start=text.index('void f_7000'+n+'(Cpu *c) {');end=text.find('\nvoid ',start+30);current=text[start:end if end>=0 else len(text)].strip();before=legacy_function(current);assert sha(before)==m['original'];lines=before.splitlines(True)
 for op in reversed(m['operations']):assert ''.join(lines[op['old_start']:op['old_end']])==op['old'];lines[op['old_start']:op['old_end']]=op['new'].splitlines(True)
 candidate=''.join(lines);assert sha(candidate)==m['candidate'];assert legacy_function(candidate)==before;checks.append(n+' exactSourceinverse')
 assert compile_bridge(before)[len(PROTOS):].strip()==candidate;checks.append(n+' exactCompiledCandidate')
 for bad in [candidate[:-1]+'catherine_native_bar_alt_unknown();\n}',candidate.replace('catherine_native_stage_alpha_alloc(x19,x20);','')if n=='083fb0'else candidate[:-1]+';\n}']:
  try:legacy_function(bad)
  except AssertionError:checks.append(n+' rejectsunknownoroldhookloss')
  else:raise AssertionError(('Unreviewedcallbackadmitted',n))
result=dict(passed=True,checks=checks,Source_writes=False,scope='Validationview inverse and exactcandidatecompiledhooks; realdisabledCcore exercisedbyaffectedcallback suites')
if a.output_root:a.output_root.mkdir(parents=True,exist_ok=True);(a.output_root/'result.json').write_text(json.dumps(result,indent=2))
print(json.dumps(result))
