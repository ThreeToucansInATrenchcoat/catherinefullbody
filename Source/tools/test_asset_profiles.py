"""Exercise the production profile and verification code with private tiny packages."""
from pathlib import Path
import json,subprocess,tempfile
R=Path(__file__).resolve().parents[2]
with tempfile.TemporaryDirectory(prefix='asset-profiles-',dir=R/'Build') as folder:
    directory=Path(folder)
    sources=[R/'Source/tests/asset_profiles_test.cs']
    items=''.join(f'<Compile Include="{p}" />'for p in sources)
    project='<Project Sdk="Microsoft.NET.Sdk"><PropertyGroup><OutputType>Exe</OutputType><TargetFramework>net10.0-windows</TargetFramework><UseWindowsForms>true</UseWindowsForms><RuntimeIdentifier>win-x64</RuntimeIdentifier><SelfContained>true</SelfContained><AssemblyName>Catherine.AssetSetup.UiTests</AssemblyName><ImplicitUsings>enable</ImplicitUsings><Nullable>enable</Nullable><EnableDefaultCompileItems>false</EnableDefaultCompileItems></PropertyGroup><ItemGroup>'+items+f'<ProjectReference Include="{R}/Source/asset_setup/AssetSetup.csproj" /></ItemGroup></Project>'
    (directory/'Tests.csproj').write_text(project,encoding='utf-8')
    subprocess.run([str(R/'Build/toolchains/dotnet10/dotnet.exe'),'run','--project',str(directory/'Tests.csproj'),'-c','Release','--',str(directory/'fixture')],check=True,cwd=R)
    target=R/'Build/japanese-compatibility/profile-tests.json';target.parent.mkdir(exist_ok=True)
    target.write_text(json.dumps(dict(passed=True,separate_receipts=True,foreign_receipt_rejected=True,independent_invalidation=True,renamed_profile_detection=True,concurrent_registry_preserves_both=True),indent=2))
