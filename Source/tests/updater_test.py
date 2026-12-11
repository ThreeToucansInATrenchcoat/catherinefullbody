"""Bounded updater checks; optional real v1.2.2 download into a private fixture."""
from pathlib import Path
import hashlib,json,os,shutil,subprocess,tempfile,sys
root=Path(__file__).resolve().parents[2]
out=root/'Build/updater-tests';out.mkdir(parents=True,exist_ok=True)
project=out/'UpdaterTests.csproj'
project.write_text('<Project Sdk="Microsoft.NET.Sdk"><PropertyGroup><OutputType>Exe</OutputType><TargetFramework>net10.0</TargetFramework><ImplicitUsings>enable</ImplicitUsings><Nullable>enable</Nullable><EnableDefaultCompileItems>false</EnableDefaultCompileItems></PropertyGroup><ItemGroup>'+''.join('<Compile Include="'+p.as_posix()+'" />'for p in [root/'Source/asset_setup/GameUpdater.cs',root/'Source/tests/updater_test.cs'])+'</ItemGroup></Project>')
def find_dotnet():
 pinned=json.loads((root/'global.json').read_text())['sdk']['version']
 executable='dotnet.exe'if os.name=='nt'else'dotnet'
 candidates=[os.environ.get('DOTNET'),os.environ.get('DOTNET_EXE')]
 if os.environ.get('DOTNET_ROOT'):candidates.append(str(Path(os.environ['DOTNET_ROOT'])/executable))
 candidates.extend([str(root/'Build/toolchains/dotnet10'/executable),shutil.which('dotnet')])
 # Local SDKs may have been retained with an archived checkout.
 candidates.extend(str(p)for p in sorted((root.parent/'old').glob('*/Build/toolchains/dotnet10/'+executable)))
 seen=set()
 for value in candidates:
  if not value:continue
  path=Path(value)
  if not path.is_file():
   found=shutil.which(value)
   if not found:continue
   path=Path(found)
  path=path.resolve()
  if path in seen:continue
  seen.add(path)
  result=subprocess.run([str(path),'--list-sdks'],capture_output=True,text=True)
  if result.returncode==0 and any(line.split()[0]==pinned for line in result.stdout.splitlines()if line.split()):return path
 raise RuntimeError(f'.NET SDK {pinned} is required; set DOTNET or DOTNET_ROOT to its installation.')

dotnet=find_dotnet()
environment=dict(os.environ,DOTNET_CLI_TELEMETRY_OPTOUT='1',DOTNET_SKIP_FIRST_TIME_EXPERIENCE='1',DOTNET_CLI_WORKLOAD_UPDATE_NOTIFY_DISABLE='1')
# No external packages are required. Keep the default checks fully offline.
nuget=out/'NuGet.Config'
nuget.write_text('<configuration><packageSources><clear /></packageSources></configuration>')
subprocess.run([str(dotnet),'build',str(project),'-c','Release','--nologo','-v','quiet','-p:RestoreConfigFile='+str(nuget)],check=True,cwd=root,env=environment)
fixture=Path(tempfile.mkdtemp(prefix='apply-v1.2.2-',dir=out))
subprocess.run([str(dotnet),str(out/'bin/Release/net10.0/UpdaterTests.dll'),str(fixture),*sys.argv[1:]],check=True,cwd=root,env=environment)
report=json.loads((fixture/'result.json').read_text())
report.update(fixture=str(fixture),dotnet=str(dotnet),inputs={str(p.relative_to(root)):hashlib.sha256(p.read_bytes()).hexdigest()for p in [root/'Source/asset_setup/GameUpdater.cs',Path(__file__).resolve(),root/'Source/tests/updater_test.cs']})
(out/'result.json').write_text(json.dumps(report,indent=2))
print('Pinned SDK:',dotnet)
print('Isolated fixture:',fixture)
