"""Version text is bounded, sanitized, executable-relative and independent of settings."""
from pathlib import Path
import json,subprocess,sys,tempfile
r=Path(__file__).resolve().parents[2];sys.path.insert(0,str(r/'Source/tools'))
from app_version import generate_default
from build_workspace import relocate_text
default=generate_default(r)
d=r/'Build/version-file-test';d.mkdir(parents=True,exist_ok=True)
source=d/'version.cpp';source.write_text(r'''#include <cassert>
#include <cstdint>
#include <string>
#include "app_version.h"
extern "C" uint64_t asset_pak_romfs_size(void){return 0;}
extern "C" uint64_t asset_pak_peek_romfs_size(void){return 0;}
extern "C" int asset_pak_peek_contains(const char*){return 0;}
extern "C" int asset_pak_peek_profile(void){return 0;}
extern "C" int asset_pak_russian_available(void){return 0;}
extern "C" const void* asset_pak_russian_font(void){return nullptr;}
int main(int argc,char**argv){
 assert(argc==2);const std::string expected=argv[1];
 assert(std::string(catherine_app_version())==expected);
 assert(std::string(catherine::app_version::label())=="[v"+expected+"]");
 assert(std::wstring(catherine::app_version::wide_label())==L"[v"+std::wstring(expected.begin(),expected.end())+L"]");
}
''')
m=json.loads((r/'Source/build-manifest.json').read_text());u=next(u for u in m['units']if u['source'].endswith('/catherine_refresh.cpp'))
c=[relocate_text(v,r)for v in u['command']if v!='-DNDEBUG'];exe=d/'version.exe'
subprocess.run(c[:c.index('-c')]+['-I'+str(r/'Source/platform'),str(source),'-luser32','-o',str(exe)],check=True)
version=d/'version.txt';settings=d/'catherine-settings.ini';marker=b'[Catherine]\nVersion=7\nAppVersion=IGNORE-ME\nFps=120\n';settings.write_bytes(marker)
cases=[(None,default),(b'',default),(b'1.2.3b','1.2.3b'),(b'  2.0-preview+3\r\n','2.0-preview+3'),(b'\xef\xbb\xbf3.0\n','3.0'),(b'a'*64,'a'*64)]
for raw in [b'bad version',b'[v1.2]',b'%s%s%n',b'1.2\x00evil',b'\xff',b'1.2\n3.4',b'a'*65,b'x'*129,b'x'*1000000,b'../../version',b'<bad>']:
 cases.append((raw,default))
with tempfile.TemporaryDirectory()as cwd:
 Path(cwd,'version.txt').write_text('WRONG-CWD');Path(cwd,'catherine-settings.ini').write_text('[Catherine]\nAppVersion=WRONG-INI\n')
 for raw,expected in cases:
  if raw is None:version.unlink(missing_ok=True)
  else:version.write_bytes(raw)
  subprocess.run([str(exe),expected],cwd=cwd,check=True,timeout=10)
  assert settings.read_bytes()==marker
print(f'PASS {len(cases)} version-file cases: valid edits, missing/empty/malformed/binary/oversized text, executable-relative lookup, both title labels and untouched settings')
