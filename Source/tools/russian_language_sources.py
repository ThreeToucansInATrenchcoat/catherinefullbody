"""Private translation-reader support; emitted indexes contain identities only."""
from pathlib import Path
import json
import game_assets as game

ROOT=Path(__file__).resolve().parents[2]

class RussianReader:
    def __init__(self,patch=None):
        self.patch=Path(patch or 'C:/catherine/russian/patch')
        manifest=json.loads((ROOT/'Source/resources/assets-required-russian.json').read_text())
        self.index=[dict(path=f['path'][6:],offset=f['romfsOffset'],size=f.get('preparedSize',f['size'])) for f in manifest['files'] if f.get('romfsOffset',-1)>=0]
        self.position=0
        self.files={}
    def seek(self,offset):self.position=offset
    def read(self,size):
        row=next(r for r in self.index if r['offset']<=self.position and self.position+size<=r['offset']+r['size'])
        name=Path(row['path']).name
        if name not in self.files:
            merged=ROOT/'Build/russian-merged'/name
            if merged.exists():self.files[name]=merged.open('rb')
            else:
                matches=list(self.patch.rglob(name));assert len(matches)==1,name
                self.files[name]=matches[0].open('rb')
        stream=self.files[name];stream.seek(self.position-row['offset']);data=stream.read(size);self.position+=len(data)
        assert len(data)==size
        return data

def readers():return game.f,RussianReader()
