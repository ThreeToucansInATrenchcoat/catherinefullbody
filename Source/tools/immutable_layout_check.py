"""Bounded immutable layout storage and copy-on-write fallback checks."""
from pathlib import Path
import json,subprocess
r=Path(__file__).resolve().parents[2];m=json.loads((r/'Source/build-manifest.json').read_text(encoding='utf-8'))
out=r/'Build/immutable-layout-check';out.mkdir(exist_ok=True);exe=out/'check.exe'
subprocess.run([m['linker'],'-std=c++20','-O2','-march=x86-64-v3','-fms-runtime-lib=static','-D_CRT_SECURE_NO_WARNINGS','-I'+str(r/'Source/native-renderer'),str(r/'Source/tests/native-renderer/validate_immutable_layout.cpp'),'-o',str(exe)],cwd=r,check=True)
subprocess.run([str(exe)],cwd=r,check=True,timeout=120)
