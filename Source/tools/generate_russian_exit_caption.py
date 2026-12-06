"""Render the added Russian piano exit caption into the existing alpha format."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[2]
TEXT = 'Выход из игры'


def main():
    font = ImageFont.truetype('C:/Windows/Fonts/segoeprb.ttf', 112)
    box = font.getbbox(TEXT)
    ink = Image.new('L', (box[2]-box[0]+8, box[3]-box[1]+8))
    ImageDraw.Draw(ink).text((4-box[0], 4-box[1]), TEXT, font=font, fill=255)
    ratio = min(560/ink.width, 132/ink.height)
    ink = ink.resize((round(ink.width*ratio), round(ink.height*ratio)), Image.Resampling.LANCZOS)
    canvas = Image.new('L', (576, 152))
    canvas.paste(ink, ((576-ink.width)//2, (152-ink.height)//2))
    values = [(value*7+127)//255 for value in canvas.tobytes()]
    runs = []
    for value in values:
        if runs and runs[-1]&7 == value and runs[-1]>>3 < 8191:
            runs[-1] += 8
        else:
            runs.append(8|value)
    assert sum(value>>3 for value in runs) == 576*152
    lines = ['#pragma once', '// Added Russian caption: Выход из игры. RLE 3-bit alpha, 576 x 152.',
             'static const uint16_t catherine_exit_caption_8[] = {']
    lines += ['    '+','.join(map(str, runs[i:i+24]))+',' for i in range(0, len(runs), 24)]
    lines += ['};', '']
    (ROOT/'Source/imports/base/guest-timing/include/native_menu_exit_russian.h').write_text('\n'.join(lines), encoding='utf-8')
    output = ROOT/'Build/russian-patch/exit-caption.png'
    output.parent.mkdir(parents=True, exist_ok=True)
    canvas.save(output)


if __name__ == '__main__':
    main()
