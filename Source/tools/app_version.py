"""version.txt is the source of the displayed release version."""
from pathlib import Path
import re
ROOT=Path(__file__).resolve().parents[2]
def default_version(root=ROOT):
    value=(root/'Source/resources/version.txt').read_text(encoding='utf-8-sig').strip()
    if not re.fullmatch(r'[A-Za-z0-9._+-]{1,64}',value):raise ValueError('Invalid version.txt')
    return value
def generate_default(root=ROOT):
    version=default_version(root)
    target=root/'Source/platform/app_version_default.h'
    text='#pragma once\n// Generated from Source/resources/version.txt by app_version.py.\n#define CATHERINE_DEFAULT_APP_VERSION "'+version+'"\n'
    if not target.exists() or target.read_text(encoding='utf-8')!=text:target.write_bytes(text.encode('utf-8'))
    return version
if __name__=='__main__':print(generate_default())
