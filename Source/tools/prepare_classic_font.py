"""Prepare the OFL Classic font for proportional Cyrillic UI text.

Requires fonttools; input is the original Chivo 1.007 E_Catherine.ttf.
Latin outlines/metrics stay unchanged. Print the exact runtime validation values.
"""
from pathlib import Path
import argparse
from fontTools.ttLib import TTFont
from fontTools.pens.ttGlyphPen import TTGlyphPen
from fontTools.pens.transformPen import TransformPen

p=argparse.ArgumentParser();p.add_argument('source',type=Path);p.add_argument('output',type=Path);a=p.parse_args()
f=TTFont(a.source);cmap=f.getBestCmap();glyphs=f.getGlyphSet();changes={}
for code in [0x401,*range(0x410,0x450),0x451]:
    name=cmap[code];glyph=f['glyf'][name];advance,bearing=f['hmtx'][name]
    if advance!=1000:continue
    pen=TTGlyphPen(glyphs)
    glyphs[name].draw(TransformPen(pen,(1,0,0,1,48-glyph.xMin,0)))
    changes[name]=(pen.glyph(),(glyph.xMax-glyph.xMin+96,48))
for name,(glyph,metrics)in changes.items():f['glyf'][name]=glyph;f['hmtx'][name]=metrics
names={1:'Classic UI',4:'Classic UI Regular',6:'ClassicUI-Regular',16:'Classic UI',17:'Regular'}
for name in f['name'].names:
    if name.nameID in names:name.string=names[name.nameID].encode(name.getEncoding())
f['head'].modified=3879401982;f.recalcTimestamp=False;a.output.parent.mkdir(parents=True,exist_ok=True);f.save(a.output)
original=TTFont(a.source);prepared=TTFont(a.output)
for code,name in cmap.items():
    if code>=0x400:continue
    assert original['hmtx'][name]==prepared['hmtx'][name]
    assert original['glyf'][name].compile(original['glyf'])==prepared['glyf'][name].compile(prepared['glyf'])
data=a.output.read_bytes();digest=14695981039346656037
for byte in data:digest=((digest^byte)*1099511628211)&((1<<64)-1)
print(f'Adjusted {len(changes)} Cyrillic glyphs; Latin unchanged. Bytes={len(data)} FNV1a64={digest}')
