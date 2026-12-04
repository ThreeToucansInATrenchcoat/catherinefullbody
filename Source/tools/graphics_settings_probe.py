"""Read a private QA process using record layouts emitted by its actual compiler."""
from pathlib import Path
import json,re,struct,subprocess
import ultrawide_game_check as q
R=Path(__file__).resolve().parents[2]

def prepare_layout():
    m=json.loads((R/'Source/build-manifest.json').read_text());u=next(u for u in m['units']if u['source'].endswith('/catherine_refresh.cpp'))
    cmd=list(u['command']);cmd.remove('-c');i=cmd.index('-o');del cmd[i:i+2]
    cmd=[a for a in cmd if not a.startswith(('-O','-flto','-fprofile'))]+['-fsyntax-only','-Xclang','-fdump-record-layouts']
    p=subprocess.run(cmd,cwd=R,capture_output=True,text=True);assert p.returncode==0,p.stderr
    result={}
    for name in ['RuntimeSettings','HostSettings']:
        blocks=[b for b in p.stdout.split('*** Dumping AST Record Layout')if '| struct catherine::'in b and '::'+name+'\n'in b]
        assert len(blocks)==1,(name,len(blocks))
        result[name]={match[2].split()[-1]:int(match[1])for line in blocks[0].splitlines()if(match:=re.match(r'\s*(\d+)\s+\|   (\S.*)$',line))}
    (R/'Build/graphics-settings/runtime-layout.json').write_text(json.dumps(result,indent=2));return result

class GraphicsProbe(q.Probe):
    def __init__(self,s,layout):
        super().__init__(s.state['pid'],s.folder/'Catherine.map');self.layout=layout
        text=(s.folder/'Catherine.map').read_text();line=next(l for l in text.splitlines()if ' ?state@?1??runtime@'in l and 'RuntimeSettings'in l)
        loaderline=next(l for l in text.splitlines()if '?state@'in l and 'CatherineDevLoadStatus'in l)
        mapped=lambda line:int(re.match(r'\s*\S+\s+\S+\s+(\w+)',line)[1],16)
        self.runtime=mapped(line)+self.loader-mapped(loaderline)
    def settings(self,group):
        names=['anti_aliasing','movie_interpolation','internal_upscaling','shadow_resolution','anisotropic_filtering','anisotropic_filtering_level','depth_of_field_scale','vsync','shadow_filtering','distortion_filter','supersampling','fps_counter']
        flags={'vsync','shadow_filtering','distortion_filter','supersampling'}
        base=self.runtime+self.layout['RuntimeSettings'][group]
        return {n:(bool(self.read(base+self.layout['HostSettings'][n],1)[0])if n in flags else struct.unpack('<i',self.read(base+self.layout['HostSettings'][n],4))[0])for n in names}
    def snapshot(self):
        return dict(active=self.settings('active_graphics'),draft=self.settings('values'),version=self.q(self.runtime+self.layout['RuntimeSettings']['graphics_version']),dimensions=self.dimensions())
