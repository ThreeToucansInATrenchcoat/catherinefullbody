"""Exercise real setup profile selection with a private extraction and patch/."""
from pathlib import Path
import subprocess, tempfile

root=Path(__file__).resolve().parents[2]
with tempfile.TemporaryDirectory(prefix='russian-profiles-',dir=root/'Build') as temporary:
    folder=Path(temporary)
    sources=[root/'Source/asset_setup'/n for n in ('Models.cs','AssetProfiles.cs','SourceDiscovery.cs')]
    sources.append(root/'Source/tests/russian_asset_profiles_test.cs')
    items=''.join(f'<Compile Include="{p}" />' for p in sources)
    (folder/'Tests.csproj').write_text('<Project Sdk="Microsoft.NET.Sdk"><PropertyGroup><OutputType>Exe</OutputType><TargetFramework>net10.0-windows</TargetFramework><ImplicitUsings>enable</ImplicitUsings><Nullable>enable</Nullable><EnableDefaultCompileItems>false</EnableDefaultCompileItems></PropertyGroup><ItemGroup>'+items+'</ItemGroup></Project>',encoding='utf-8')
    subprocess.run([str(root/'Build/toolchains/dotnet10/dotnet.exe'),'run','--project',str(folder/'Tests.csproj'),'-c','Release','--',str(folder/'fixture')],cwd=root,check=True)
