from pathlib import Path
import json,re,hashlib,argparse
ap=argparse.ArgumentParser();ap.add_argument('--output-root',type=Path,required=True);a=ap.parse_args();O=a.output_root.resolve();before=(O/'actual-source/fixture.cpp').read_text();after=(O/'fixture.cpp').read_text();rows=[]
def body(s,name):
 a=s.index('void '+name+'(Cpu *c) {');z=s.index('\n}',a)+2;return s[a:z]
for name in re.findall(r'void (\w+)\(Cpu \*c\) \{',before):
 b=body(before,name)
 if name=='f_70005c8010':
  a=body(after,'actual_sine_import').replace('void actual_sine_import(', 'void f_70005c8010(',1)
 else:
  a=body(after,name);a=re.sub(r' cf_native_[a-z]+\([^;\n]*\);','',a);a=a.replace(' uint32_t model_delta=0;','').replace(' model_delta=(uint32_t)c->v[0];','').replace(' const uint64_t model_caller=c->x[30];','')
 assert a==b,name
 rows.append({'function':name,'outside_additive_hooks_byte_exact':True,'original_lf_sha256':hashlib.sha256(b.encode()).hexdigest()})
assert'catherine_native_walk_sample'not in(O/'native_confessional_model_a.h').read_text()
(O/'source-preservation.json').write_text(json.dumps({'passed':True,'actual_function_bodies':len(rows),'functions':rows,'private_import_wrapper':'test-only exact128B host span around unchanged actual import body','readonly_window_alignment':'test-only alignas16 backing for original SourceLD128; values unchanged','no_sampler_in_core':True},indent=2));print(json.dumps({'passed':True,'actual_functions_reverse_exact':len(rows)}))
