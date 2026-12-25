"""Check poll routing and response handling offline. Never pass the live-test flag."""
from pathlib import Path
import json,os,subprocess
root=Path(__file__).resolve().parents[2];out=root/'Build/confessional-poll-routing-test';out.mkdir(exist_ok=True)
windows=os.name=='nt'
cc=json.loads((root/'Source/build-manifest.json').read_text())['compiler'] if windows else os.environ.get('CXX','clang++')
exe=out/('test.exe' if windows else 'test')
subprocess.run([cc,'-std=c++20','-O2',str(root/'Source/polls/client_test.cpp'),
                *(['-lwinhttp'] if windows else ['-pthread','-ldl']),'-o',str(exe)],check=True)
subprocess.run([str(exe)],check=True)
print('PASS offline Western overlay poll routing, native regional buckets, incomplete-pack suppression and response isolation')
