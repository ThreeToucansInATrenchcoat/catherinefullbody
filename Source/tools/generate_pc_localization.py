"""Regenerate or check the compiled PC Config translation catalog."""
from pathlib import Path
import argparse,json
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--check',action='store_true');args=p.parse_args()
m=json.loads((ROOT/'Source/resources/pc-localization.json').read_text(encoding='utf-8'))
assert m['languages']==['en','fr','de','it','es','ja','zh-TW','ko','ru']
lines=['#pragma once','// Generated from Source/resources/pc-localization.json.','struct CatherinePcTranslation { const char *english; const char *translated[8]; };','static const CatherinePcTranslation catherine_pc_translations[] = {']
for key,values in m['strings'].items():
    assert set(values)==set(m['languages'][1:]) and all(values.values()),key
    assert all(len(s)<=63 for s in values.values()),key
    lines.append('    {'+json.dumps(key,ensure_ascii=True)+', {'+', '.join(json.dumps(values[x],ensure_ascii=True)for x in m['languages'][1:])+'}},')
lines+=['};',''];data='\n'.join(lines).encode('ascii')
output=ROOT/'Source/imports/base/guest-timing/include/pc_localization_data.h'
if args.check:assert output.read_bytes()==data,'Run Source/tools/generate_pc_localization.py'
else:output.write_bytes(data)
print(f"{len(m['strings'])} PC strings complete in all nine languages; generated catalog matches.")
