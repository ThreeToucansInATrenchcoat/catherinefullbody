"""The sole game build entry point. All outputs stay under Build/."""
from pathlib import Path
import os,sys,argparse,json,subprocess,concurrent.futures,time,hashlib,functools,shutil,re
R=Path(__file__).resolve().parent;S=R/'Source';B=R/'Build';M=json.loads((S/'build-manifest.json').read_text());p=argparse.ArgumentParser();p.add_argument('--rebuild',action='store_true');p.add_argument('--check-dependencies',action='store_true');p.add_argument('--output');p.add_argument('--jobs',type=int,default=4);p.add_argument('--pgo',action='store_true',help='then rebuild with Build/perf/pgo/merged.profdata + ThinLTO (the release configuration)');p.add_argument('--cpu',choices=['automatic','standard','compatible'],default='automatic',help='Default: AVX base with automatic AVX2 kernels on Windows and Linux; standard: legacy AVX2; compatible: Windows developer AVX-only build');p.add_argument('--tune',choices=['generic','sandybridge','ivybridge'],default='generic');a=p.parse_args()
from Source.tools.build_workspace import configure_workspace, relocate_text
M=configure_workspace(R,M)
from Source.tools.app_version import generate_default
release_version=generate_default(R)
B.mkdir(exist_ok=True)
shutil.copy2(S/"resources/version.txt",B/"version.txt")
compatible=a.cpu=='compatible'
automatic=a.cpu=='automatic'
from Source.tools.cpu_build_profile import configure as configure_cpu, link_response as cpu_link_response
if not compatible and a.output and a.output.lower().startswith('catherine-compatible'):
 raise SystemExit('Catherine-compatible.exe requires --cpu compatible.')
if not compatible and a.tune!='generic':raise SystemExit('--tune applies to --cpu compatible.')
if compatible:
 if sys.platform=='linux':raise SystemExit('The compatible CPU comparison build currently targets Windows.')
 a.output=a.output or 'Catherine-compatible.exe'
 if a.output.lower()not in ['catherine-compatible.exe','catherine-compatible-test.exe','catherine-compatible-tuned.exe']:raise SystemExit('Use a compatible build output name; the standard build stays separate.')
profile_objects,excluded_objects=configure_cpu(M,B,a.cpu,a.tune)
if sys.platform == 'linux':
 sys.dont_write_bytecode=True
 from Source.tools.build_linux import run_linux
 run_linux(R,M,a)
 raise SystemExit(0)
a.output=a.output or 'catherine.exe';assert a.output.lower()in ['catherine.exe','catherine1.exe','catherine2.exe','catherine-compatible.exe','catherine-compatible-test.exe','catherine-compatible-tuned.exe'];L=B/('logs-automatic' if automatic else 'logs-compatible' if compatible else 'logs');L.mkdir(exist_ok=True);rows=[]
(B/'obj').mkdir(exist_ok=True)
CREATE_NO_WINDOW={"creationflags":0x08004000} if os.name=='nt' else {}
STAMP=B/('obj-automatic' if automatic else 'obj-compatible' if compatible else 'obj')/'build-stamps.json';stamps=json.loads(STAMP.read_text())if STAMP.exists()else{}
@functools.lru_cache(None)
def digest(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def signature(row):return hashlib.sha256(json.dumps([row["command"],[(f,digest(f))for f in sorted(set(row["dependencies"]))]],sort_keys=True).encode()).hexdigest()
def run(row):
 c=list(row['command']);i=row['id'];log=L/f'{i:03d}.log'
 if a.check_dependencies:
  c.remove('-c');n=c.index('-o');del c[n:n+2];c+=['-M','-MF',str(L/f'{i:03d}.d'),'-MT','DEP']
 elif not a.rebuild and Path(row['object']).exists()and stamps.get(str(i))==signature(row):return dict(id=i,status='CACHED')
 q=subprocess.run(c,cwd=R,capture_output=True,text=True,**CREATE_NO_WINDOW);log.write_text(q.stdout+q.stderr);return dict(id=i,status='PASS'if not q.returncode else'FAIL',log=str(log))
with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs)as pool:
 for row in pool.map(run,M['units']):
  rows.append(row)
  if row['status']=='FAIL':print('FAIL',row,flush=True)
  elif len(rows)%25==0:print('Checked',len(rows),'/',len(M['units']),flush=True)
(L/'last-build.json').write_text(json.dumps(rows,indent=2));assert all(x['status']!='FAIL'for x in rows),f'Compile failed; see {L}'
STAMP.write_text(json.dumps({str(u['id']):signature(u)for u in M['units']},indent=2))if not a.check_dependencies else None
if a.check_dependencies:print('All source dependencies resolve.');raise SystemExit(0)
from Source.tools.build_interpolation import build as build_interpolation
build_interpolation(R,M['linker'])
# Statically link setup and shader conversion into the game process.
local_dotnet=B/'toolchains/dotnet10/dotnet.exe'
shared_dotnet=Path('C:/catherine/recomp/Build/toolchains/dotnet10/dotnet.exe')
dotnet=str(local_dotnet) if local_dotnet.is_file() else str(shared_dotnet) if shared_dotnet.is_file() else 'dotnet'
from Source.tools.build_native_setup import build as build_native_setup
native_setup_link=build_native_setup(R,dotnet,M['units'][0]['command'][0],a.jobs)
required_manifest=S/'resources/assets-required.json'
if not (B/'assets-required.json').exists() or (B/'assets-required.json').read_bytes()!=required_manifest.read_bytes():
 (B/'assets-required.json').write_bytes(required_manifest.read_bytes())
res=M['resource'];q=subprocess.run([res['compiler'],'/fo',res['output'],res['source']],cwd=R,capture_output=True,text=True,**CREATE_NO_WINDOW);assert not q.returncode,q.stderr
shutil.copytree(S/'CathAssets',B/'CathAssets',dirs_exist_ok=True)
shutil.copy2(R/'recomplauncher.json',B/'recomplauncher.json')
shutil.copy2(S/'resources/Catherine-Languages.zip',B/'Catherine-Languages.zip')
for resource_name in ('SMAA-LICENSE.txt','LIBDEFLATE-LICENSE.txt','assets-required-jpn.json','assets-required-asian.json','assets-required-russian.json','assets-profiles.json','Catherine Japanese.cmd','Catherine Asian.cmd','Catherine Russian.cmd','Play Russian.cmd','Catherine DEV.cmd','DEV-MODE.txt','INSTALL-ASSETS.txt','CUTSCENES.txt','cutscene-catalog.json'):
 shutil.copyfile(S/'resources'/resource_name,B/resource_name)
# Build/ outputs may be hard links shared with archived copies in Old/. The linker
# rewrites its map in place, which would silently alter every linked archive copy.
# Move each existing output name aside first (a rename keeps the archived links
# intact), and keep catherine1/2 maps and PDBs separate from the primary ones.
primary=a.output.lower()=='catherine.exe';stem=Path(a.output).stem
rsp=B/'Catherine.rsp'
if not primary or automatic or compatible or native_setup_link:
 text=relocate_text(rsp.read_text(),R)
 if not primary:text=text.replace('Build/Catherine.map','Build/'+stem+'.map').replace('Build/Catherine.pdb','Build/'+stem+'.pdb')
 text=cpu_link_response(text,profile_objects,excluded_objects,a.cpu)+native_setup_link
 rsp=B/(stem+('-automatic' if automatic else '')+'.rsp');rsp.write_text(text)
aside={n:B/(n+'.prelink') for n in [('Catherine' if primary else stem)+'.map',('Catherine' if primary else stem)+'.pdb',a.output]}
linked=False
try:
 for n,t in aside.items():
  if t.exists()and not(B/n).exists():os.replace(t,B/n)
  elif t.exists():t.unlink()
  if (B/n).exists():os.replace(B/n,t)
 q=subprocess.run([M['linker'],'@'+str(rsp),'-o',str(B/a.output)],cwd=R,capture_output=True,text=True,**CREATE_NO_WINDOW);(L/'link.log').write_text(q.stdout+q.stderr)
 linked=q.returncode==0
finally:
 for n,t in aside.items():
  if t.exists():
   if not linked:os.replace(t,B/n)
   else:t.unlink()
assert not q.returncode,q.stderr;print('Built',B/a.output,flush=True)
# --pgo: the release configuration. Profile-guided + ThinLTO objects go to Build/obj-pgo/use-lto (the training
# profile is Build/perf/pgo/merged.profdata; Build/perf/pgo/pgo_build.py gen retrains it). The result replaces the
# requested output by rename, so hard-linked archive copies are never written.
if a.pgo and not M.get('native_release'):
 q=subprocess.run([sys.executable,str(B/'perf/pgo/pgo_build.py'),'use',str(max(a.jobs,8)),'lto','catherine2'],cwd=R)
 assert q.returncode==0,'PGO build failed'
 stem=Path(a.output).stem;primary=a.output.lower()=='catherine.exe'
 for n,t in [('catherine2.exe',a.output),('catherine2.map','Catherine.map' if primary else stem+'.map'),('catherine2.pdb','Catherine.pdb' if primary else stem+'.pdb')]:
  os.replace(B/n,B/t)
 print('Built (PGO + ThinLTO)',B/a.output,flush=True)
if M.get('native_release'):
 from Source.tools.embed_error_symbols import embed
 symbols=embed(B/a.output,B/('Catherine.map' if primary else stem+'.map'))
 print('Embedded crash function index:',symbols['symbols'],'functions',flush=True)
 report=dict(M['native_release'],exe_sha256=hashlib.sha256((B/a.output).read_bytes()).hexdigest(),compiled_units=len(M['units']),default_native_source=True)
 version=release_version
 report.update(version=version,gpu_skinning=False,extra_recording_thread=True)
 report["description"]=report.get("description","").replace("inline Vulkan recording","ordered Vulkan recorder worker")
 if automatic:report.update(cpu_baseline='x86-64-v2 + AVX',requires_avx=True,requires_avx2=False,requires_fma=False,automatic_avx2=True,avx2_kernels=5,cpu_tuning='generic')
 if compatible:report.update(cpu_baseline='x86-64-v2 + AVX',requires_avx=True,requires_avx2=False,requires_fma=False,cpu_tuning=a.tune)
 (B/(Path(a.output).stem+'.build.json')).write_text(json.dumps(report,indent=2))
 if primary:
  (B/'native-verification.json').write_text(json.dumps(report,indent=2))
  (B/'BUILD-INFO.txt').write_text('Catherine Full Body - default native source build\nVersion '+report['version']+'\nSHA256 '+report['exe_sha256']+'\nO3 + ThinLTO + selected PGO profile.\nCPU: '+('AVX base with automatic AVX2 kernels' if automatic else 'AVX-only' if compatible else 'AVX2 standard target')+'.\nCPU skinning only; ordered Vulkan recording worker enabled by default in this local Beta candidate.\nAutomatic/manual shadow quality and the high-refresh sheep-push fix included.\n')
