"""Verify translation preparation against private extracted Western inputs."""
from pathlib import Path
import argparse, subprocess, tempfile

root=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source',type=Path,default=Path('C:/catherine/russian'))
args=parser.parse_args()
with tempfile.TemporaryDirectory(prefix='russian-modules-',dir=root/'Build') as temporary:
    folder=Path(temporary);source=root/'Source/asset_setup'
    items=''.join(f'<Compile Include="{source/n}" />' for n in ('Models.cs','NsoImages.cs','NsoTranslation.cs','ModuleCompatibility.cs'))
    items+=f'<Compile Include="{root/"Source/tests/russian_module_test.cs"}" />'
    for name,key in [('main-93a79c77.xor.zlib','Main93a79c77'),('main-japanese.bsdiff.zlib','MainJapanese'),('main-asian.bsdiff.zlib','MainAsian')]:
        items+=f'<EmbeddedResource Include="{source/"Compatibility"/name}" LogicalName="Catherine.AssetSetup.Compatibility.{key}" />'
    (folder/'Tests.csproj').write_text('<Project Sdk="Microsoft.NET.Sdk"><PropertyGroup><OutputType>Exe</OutputType><TargetFramework>net10.0-windows</TargetFramework><ImplicitUsings>enable</ImplicitUsings><Nullable>enable</Nullable><EnableDefaultCompileItems>false</EnableDefaultCompileItems></PropertyGroup><ItemGroup>'+items+'</ItemGroup></Project>',encoding='utf-8')
    subprocess.run([str(root/'Build/toolchains/dotnet10/dotnet.exe'),'run','--project',str(folder/'Tests.csproj'),'-c','Release','--',str(root),str(args.source.resolve())],cwd=root,check=True)
