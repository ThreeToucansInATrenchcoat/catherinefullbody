"""Offline Linux desktop update flow, using the actual UI controller."""
from pathlib import Path
import os,shutil,subprocess,json
root=Path(__file__).resolve().parents[2]
out=root/'Build/linux-desktop-update-test';out.mkdir(exist_ok=True)
exe='dotnet.exe' if os.name=='nt' else 'dotnet'
candidates=[os.environ.get('DOTNET'),shutil.which('dotnet'),str(root/'Build/toolchains/dotnet10'/exe)]
candidates+=list((root.parent/'old').glob('*/Build/toolchains/dotnet10/'+exe))
pinned=json.loads((root/'global.json').read_text())['sdk']['version']
dotnet=next(str(p) for p in candidates if p and Path(p).is_file() and any(line.startswith(pinned+' ') for line in subprocess.check_output([str(p),'--list-sdks'],text=True).splitlines()))
project=out/'test.csproj'
sources=[root/'Source/asset_setup/LanguageBundle.cs',root/'Source/asset_setup_linux/DesktopSetup.cs',root/'Source/tests/linux_desktop_updates_test.cs']
project.write_text('<Project Sdk="Microsoft.NET.Sdk"><PropertyGroup><TargetFramework>net10.0</TargetFramework><OutputType>Exe</OutputType><ImplicitUsings>enable</ImplicitUsings><Nullable>enable</Nullable><EnableDefaultCompileItems>false</EnableDefaultCompileItems></PropertyGroup><ItemGroup>'+''.join('<Compile Include="'+str(p)+'" />' for p in sources)+'</ItemGroup></Project>')
subprocess.run([dotnet,'run','--project',str(project),'-c','Release','--no-launch-profile'],check=True,cwd=root)
