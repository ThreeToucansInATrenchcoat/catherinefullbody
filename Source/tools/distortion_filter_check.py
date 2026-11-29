"""Verify the distortion policy against the user's original texture; no assets are emitted into source."""
from pathlib import Path
import json,subprocess
import game_assets as game
ROOT=Path(__file__).resolve().parents[2]
out=ROOT/'Build/distortion-filter';out.mkdir(exist_ok=True)
entry=next(e for e in game.cpk_entries('data/Base.cpk')if e['path']=='shaders/distortion.dds')
fixture=out/'western-distortion.dds';fixture.write_bytes(game.read_entry(entry))
manifest=json.loads((ROOT/'Source/build-manifest.json').read_text())
exe=out/'policy.exe'
subprocess.run([manifest['linker'],'-std=c++17','-O2','-I'+str(ROOT/'Source/imports/graphics/src'),str(ROOT/'Source/tests/distortion_filter_test.cpp'),'-o',str(exe)],check=True)
subprocess.run([str(exe),str(fixture)],check=True)
