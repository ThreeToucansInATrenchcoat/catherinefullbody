"""Build the Config ADVANCED mask from our generated source lettering."""
from pathlib import Path
from PIL import Image
import argparse
ROOT=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser();parser.add_argument('--check',action='store_true');args=parser.parse_args()
source=ROOT/'Source/artwork/advanced-heading.png'
mask=Image.open(source).convert('RGBA').getchannel('A')
mask=mask.crop(mask.point(lambda alpha:255 if alpha>80 else 0).getbbox())
mask.thumbnail((264,62),Image.Resampling.LANCZOS)
cell=Image.new('L',(280,80));cell.paste(mask,((280-mask.width)//2,(78-mask.height)//2))
data=cell.tobytes()
text='// Generated from Source/artwork/advanced-heading.png; original generated lettering only.\n'
text+=',\n'.join(','.join(str(value)for value in data[i:i+64])for i in range(0,len(data),64))+'\n'
output=ROOT/'Source/imports/graphics/src/nvn/advanced_heading_alpha.inc'
if args.check:assert output.read_text(encoding='utf-8')==text,'Regenerate the ADVANCED heading mask'
else:output.write_text(text,encoding='utf-8',newline='\n')
print('Bundled generated ADVANCED artwork matches its source asset')
