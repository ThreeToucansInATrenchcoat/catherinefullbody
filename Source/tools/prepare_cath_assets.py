"""Stage the supplied PC UI artwork and build the runtime's lossless icon bundle."""
from pathlib import Path
import hashlib,io,json,shutil,struct
from PIL import Image,ImageOps
ROOT=Path(__file__).resolve().parents[2]
def bundle_icons(target):
 images=[]
 for p in sorted((target/'Prompts').rglob('*.png')):
  if 'sprite'in p.name.lower():continue
  image=Image.open(p).convert('RGBA');bounds=image.getbbox()
  if bounds:image=image.crop(bounds)
  name=p.relative_to(target/'Prompts').as_posix().encode();data=image.tobytes();images.append(struct.pack('<H',len(name))+name+struct.pack('<HHI',*image.size,len(data))+data)
 (target/'prompts.rgba').write_bytes(b'CATRIMG1'+struct.pack('<I',len(images))+b''.join(images))
 return len(images)

def main(icons_only=False):
 target=ROOT/'Source/CathAssets';target.mkdir(exist_ok=True);icons=target/'Prompts'
 shutil.copytree(ROOT/'keysource',icons,dirs_exist_ok=True)
 # Approved PS5 Create artwork; PS4 continues using the supplied Share icon.
 create=Image.open(ROOT/'Source/artwork/ps5-create.png').convert('RGBA')
 bounds=create.getchannel('A').point(lambda alpha:255 if alpha>=32 else 0).getbbox()
 create=ImageOps.contain(create.crop(bounds),(96,96),Image.Resampling.LANCZOS)
 badge=Image.new('RGBA',(128,128));badge.alpha_composite(create,((128-create.width)//2,(128-create.height)//2))
 badge.save(icons/'P5Gamepad/Default/T_P5_Create.png')
 if icons_only:
  count=bundle_icons(target)
  manifest=target/'artwork-manifest.json';metadata=json.loads(manifest.read_text());metadata['icons']=count
  manifest.write_text(json.dumps(metadata,indent=2)+'\n')
  for name in ['prompts.rgba','artwork-manifest.json']:shutil.copyfile(target/name,ROOT/'Build/CathAssets'/name)
  shutil.copyfile(icons/'P5Gamepad/Default/T_P5_Create.png',ROOT/'Build/CathAssets/Prompts/P5Gamepad/Default/T_P5_Create.png')
  print('Prepared',count,'icons; existing tutorial bundles preserved')
  return
 records=[];extra=Path('C:/Users/scott/Desktop/ps4-and-keyboard-mouse-tutorial-images');actions=['dpad','left-trigger','right-stick','right-trigger']
 families={'PS5':[Path('C:/Users/scott/Desktop/Old')/n for n in ['1 (2).png','2 (2).png','3.png','4.png']]}
 for family,prefix in [('Xbox','xbox-controller'),('Switch','switch'),('PS4','ps4'),('KeyboardMouse','kb')]:families[family]=[extra/f'{prefix}-{a}.png'for a in actions]
 families['KeyboardMouse'][3]=ROOT/'Source/artwork/keyboard-autoplay-e.png'
 for family,sources in families.items():
  tutorial=target/'Tutorials'/family;tutorial.mkdir(parents=True,exist_ok=True);bc3=[]
  for i,src in enumerate(sources,1):
   dst=tutorial/f'{i}.png';shutil.copyfile(src,dst)
   canvas=Image.new('RGBA',(1024,1024));image=ImageOps.contain(Image.open(dst).convert('RGBA'),(480,337),Image.Resampling.LANCZOS);canvas.alpha_composite(image,(130+(480-image.width)//2,168+(337-image.height)//2))
   output=io.BytesIO();canvas.save(output,format='DDS',pixel_format='DXT5');data=output.getvalue();assert data[84:88]==b'DXT5'and len(data)==1048576+128;bc3.append(data[128:])
   record=dict(path=dst.relative_to(target).as_posix(),source=src.name,sha256=hashlib.sha256(dst.read_bytes()).hexdigest())
   if src.is_relative_to(ROOT):record['source_path']=src.relative_to(ROOT).as_posix()
   records.append(record)
  (tutorial/'tutorial.bc3').write_bytes(b''.join(bc3))
 for folder in [target,ROOT/'Build/CathAssets']:(folder/'dualsense-tutorial.bc3').unlink(missing_ok=True)
 count=bundle_icons(target)
 (target/'artwork-manifest.json').write_text(json.dumps(dict(icons=count,tutorials=records),indent=2)+'\n')
 shutil.copytree(target,ROOT/'Build/CathAssets',dirs_exist_ok=True)
 print('Prepared CathAssets:',count,'individual icons and twenty tutorial PNGs across five input families; runtime bundle', (target/'prompts.rgba').stat().st_size,'bytes')
if __name__=='__main__':
 import argparse
 parser=argparse.ArgumentParser();parser.add_argument('--icons-only',action='store_true',help='Rebuild prompts without external tutorial source images')
 main(parser.parse_args().icons_only)
