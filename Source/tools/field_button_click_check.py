"""Click fresh painted field-menu confirmation buttons in a private QA process."""
from pathlib import Path
import argparse, ctypes as C, json, re, struct, time
import cv2
import numpy as np
from PIL import Image
import ultrawide_game_check as q

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('folder', type=Path)
parser.add_argument('--pid', type=int, required=True)
parser.add_argument('--label', default='field-no-clicks')
parser.add_argument('--yes', action='store_true')
args = parser.parse_args()
q.hidden_window(args.pid)
probe = q.Probe(args.pid, args.folder/'Catherine.map')
pad = q.Pad(args.pid)
serial, click = struct.unpack('<II', C.string_at(pad.data+88, 8))
map_text=(args.folder/'Catherine.map').read_text()
modules=(C.c_void_p*64)()
needed=q.W.DWORD()
assert q.k.K32EnumProcessModules(probe.handle,modules,C.sizeof(modules),C.byref(needed))
preferred=int(re.search(r'Preferred load address is\s+([0-9a-fA-F]+)',map_text)[1],16)
cursor_line=next(line for line in map_text.splitlines() if ' catherine_menu_cursor_owners.' in line)
cursor_address=modules[0]+int(cursor_line.split()[2],16)-preferred
question_line=next(line for line in map_text.splitlines() if ' catherine_pc_question_mouse_owner' in line)
question_address=modules[0]+int(question_line.split()[2],16)-preferred

def cursors():
    return int.from_bytes(probe.read(cursor_address,4),'little')

def root():
    return int.from_bytes(probe.read(probe.q(probe.q(0x7000d02610)+16)+4, 4), 'little')

def capture(label):
    frames = args.folder/'frames'
    before = {p: p.stat().st_mtime_ns for p in frames.glob('*.ppm')}
    (args.folder/'dump_frames').write_text('1 1\n')
    deadline = time.monotonic()+12
    while time.monotonic() < deadline:
        for path in frames.glob('*.ppm'):
            if before.get(path) == path.stat().st_mtime_ns:
                continue
            try:
                picture = Image.open(path).convert('RGB')
                picture.load()
            except OSError:
                continue
            target = args.folder/(label+'.png')
            picture.save(target)
            path.replace(args.folder/(label+'.ppm'))
            return np.asarray(picture), str(target)
        time.sleep(.02)
    raise TimeoutError(label)

def painted_button(rgb):
    h,w = rgb.shape[:2]
    r,g,b = (rgb[:,:,i].astype(int) for i in range(3))
    mask = ((r>140)&(r>g*1.8)&(b>g*1.2)&(b>80)).astype('uint8')
    mask[:int(h*.24)] = 0
    mask[int(h*.48):] = 0
    mask[:,:int(w*.38)] = 0
    mask[:,int(w*.62):] = 0
    count, labels, stats, centers = cv2.connectedComponentsWithStats(mask)
    assert count>1, 'No field menu brush in the frame'
    index = 1+np.argmax(stats[1:,4])
    assert stats[index,4]>40
    return labels==index, stats[index]

samples=[]
try:
    expected_root = root()
    assert expected_root in (22,23), expected_root
    trials=[(.4,-.35)] if args.yes else [(x,y) for y in (-.4,0,.4) for x in (-.4,0,.4)]
    if args.yes:
        pad.key(87)
        time.sleep(.8)
    for i,(fx,fy) in enumerate(trials):
        assert cursors()&2, 'Expected an open native field confirmation'
        question=probe.q(question_address)
        assert question and int.from_bytes(probe.read(question+8,4),'little')==4
        assert int.from_bytes(probe.read(question+0xec,4),'little')==(0 if args.yes else 1)
        rgb,image = capture(f'{args.label}-{i}')
        mask, (x,y,w,h,area) = painted_button(rgb)
        assert w < rgb.shape[0]*.4, 'Expected the narrow Yes/No brush'
        px,py=round(x+w*(.5+fx)),round(y+h*(.5+fy))
        # Lettering and irregular painted corners can leave a transparent point
        # inside the bounding box. Use its nearest actually painted pixel.
        if not mask[py,px]:
            yy,xx=np.where(mask)
            nearest=np.argmin((xx-px)**2+(yy-py)**2)
            px,py=int(xx[nearest]),int(yy[nearest])
        height,width=rgb.shape[:2]
        cx=round((px-(width-height*16/9)/2)*1080/height)
        cy=round(py*1080/height)
        serial+=1
        click+=1
        C.memmove(pad.data+80,struct.pack('<iiIII',cx,cy,serial,click,1),20)
        time.sleep(3.2)
        if args.yes:
            deadline=time.monotonic()+12
            while root()!=2 and time.monotonic()<deadline:
                time.sleep(.1)
            passed=root()==2
            after=None
        else:
            after,after_path=capture(f'{args.label}-{i}-after')
            # Native field No resumes the field directly. A main-menu return
            # is also distinguishable from an unchanged narrow question.
            if root()!=expected_root:
                cancelled=False
            elif cursors()&2:
                _,after_stats=painted_button(after)
                cancelled=after_stats[2]>height*.4
            else:
                cancelled=True
            passed=root()==expected_root and cancelled
        samples.append(dict(fx=fx,fy=fy,point=[cx,cy],native_pixel=[px,py],
                            pixel_rgb=rgb[py,px].tolist(),root=root(),passed=bool(passed),image=image))
        print(json.dumps(samples[-1]),flush=True)
        if not passed:
            break
        if not args.yes:
            if not cursors()&2:
                pad.key(27)
                time.sleep(1.2)
            serial+=1
            click+=1
            C.memmove(pad.data+80,struct.pack('<iiIII',960,411,serial,click,1),20)
            time.sleep(1.8)
    report=dict(passed=len(samples)==len(trials) and all(row['passed'] for row in samples),
                exe_sha256=q.sha(args.folder/'Catherine.exe'),button='Yes' if args.yes else 'No',samples=samples)
    (args.folder/(args.label+'.json')).write_text(json.dumps(report,indent=2))
finally:
    pad.close()
    probe.close()
