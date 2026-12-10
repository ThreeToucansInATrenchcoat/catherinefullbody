from pathlib import Path
import re,json
P=Path(__file__).parent;a=(P/'196010.authored.c').read_text();b=(P/'196010.source.c').read_text();line='    catherine_scripted_boss_camera_reset(x19);\n';assert b.count(line)==1;assert b.replace(line,'')==a
calls=lambda s:re.findall(r'\b(f_7000[0-9a-f]+)\(c\)',s)
assert calls(a)==calls(b)
print(json.dumps({'passed':True,'callback':'196010','inverse_exact':True,'original_calls_retained':len(calls(a)),'new_calls':1,'scope':'purehost pre-mode0 hook; leaf hooks retained'}))

base=(P/'baseline_header.h').read_text();current=(P/'native_scripted_boss_camera.h').read_text()
legacy_tail=base[base.index(' if(vt==0x7000ac34e0ull){'):base.index('\nunsigned catherine_scripted_boss_camera_begin',base.index(' if(vt==0x7000ac34e0ull){'))]
legacy_current=current[current.index('static int sc_legacy_key('):current.index('static int sc_profile_key(')]
assert legacy_current[legacy_current.index(' if(vt==0x7000ac34e0ull){'):].strip()==legacy_tail.strip()
assert current.index('if(sc_legacy_key(owner,vt,night,floor,action,key))')<current.index('sc_branch0_key(owner,vt,night,floor,action,key)')
print(json.dumps({'passed':True,'legacy_classifier_body_exact6b4':True,'legacy_match_priority_first':True,'old3_branch0_retarget_policy':'unchanged; desired change rearms'}))
