"""Render and check setup layouts on a private desktop without user focus or input."""
from pathlib import Path
import json, subprocess, tempfile
from test_asset_setup_clean_install import parent,ROOT
dotnet=ROOT/'Build/toolchains/dotnet10/dotnet.exe'
subprocess.run([str(dotnet)if dotnet.exists()else'dotnet','build',str(ROOT/'Source/tests/asset_setup_ui/AssetSetupUiTests.csproj'),'-c','Release','--nologo','-v','quiet'],cwd=ROOT,check=True)
exe=ROOT/'Build/asset-setup/ui-check/bin/Release/net10.0-windows/win-x64/Catherine.AssetSetup.UiTests.exe'
out=Path(tempfile.mkdtemp(prefix='setup-window-',dir=ROOT/'Build/asset-setup'))
parent(False,[str(exe),str(out)])
report=json.loads((out/'result.json').read_text());report['screenshots']=str(out)
(ROOT/'Build/asset-setup/setup-window-tests.json').write_text(json.dumps(report,indent=2))
print(json.dumps(report,indent=2))
