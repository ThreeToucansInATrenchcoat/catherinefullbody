"""Standalone settings round-trip, legacy migration, native Config and malformed-value checks."""
import configparser
import os
import tempfile
import json
from pathlib import Path
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[2]
import sys
sys.path.insert(0, str(ROOT))
from Source.tools.build_workspace import configure_workspace
BUILD = ROOT / "Build"
OUT = BUILD / "ini-config-test"
INI = OUT / "catherine-settings.ini"
EXE = OUT / "catherine2.exe"

def check(mode):
    subprocess.run([str(EXE), mode], cwd=OUT, check=True, timeout=15)

def load():
    config = configparser.ConfigParser()
    config.read(INI, encoding="utf-8")
    return config

def compile_settings_test(source, exe):
    out = exe.parent
    units = configure_workspace(ROOT, json.loads((ROOT / "Source/build-manifest.json").read_text()))["units"]
    unit = next(u for u in units if u["source"].endswith("/catherine_refresh.cpp"))
    # The settings reader discovers community packs via miniz and Zstandard.
    objects = []
    miniz = next(u["command"] for u in units if u["source"].endswith("/miniz.c"))
    for src in ("miniz/miniz.c", "miniz/miniz_tinfl.c", "miniz/miniz_zip.c", "zstd/zstddeclib.c"):
        path = ROOT / "Source/imports/base/third_party" / src
        obj = out / (path.stem + ".obj")
        subprocess.run(miniz[:miniz.index("-c")-1] + [str(path), "-c", "-o", str(obj)],
                       cwd=out, check=True)
        objects.append(str(obj))
    command = [argument for argument in unit["command"] if argument != "-DNDEBUG"]
    subprocess.run(command[:command.index("-c")] + ["-I"+str(ROOT/"Source/platform"), str(source),
                   *objects, "-luser32", "-o", str(exe)], cwd=out, check=True)

def main():
    OUT.mkdir(exist_ok=True)
    compile_settings_test(ROOT / "Source/tools/settings_ini_check.cpp", EXE)
    protected = {name: (BUILD / name).read_bytes() for name in ("save.dat", "catherine-settings.ini")
                 if (BUILD / name).is_file()}
    try:
        INI.write_text("[Catherine]\n")
        with tempfile.TemporaryDirectory(dir=OUT) as folder:
            exe=Path(folder)/EXE.name
            shutil.copy2(EXE,exe)
            data=Path(folder)/"data"
            data.mkdir()
            (data/"catherine-settings.ini").write_text("[Catherine]\nTextLanguage=ru\n")
            import zipfile
            with zipfile.ZipFile(ROOT/"Source/resources/Catherine-Languages.zip") as archive:
                archive.extract("ru.pak",data)
            def russian(mode):
                subprocess.run([exe,"ru-"+mode],cwd=data,env=dict(os.environ,RECOMPLAUNCHER_DATA=str(data)),check=True,timeout=15)
            russian("community")
            # No assets.pak required. Keep originals, existing packs and unrelated files intact.
            (exe.parent/"hi.pak").write_bytes(b"manual")
            (exe.parent/"assets.pak").write_bytes(b"unrelated")
            (exe.parent/"ru.pak").write_bytes(b"stale")
            (data/"LanguagePacks").mkdir()
            (data/"LanguagePacks/ar.pak").write_bytes(b"installed")
            (exe.parent/"ar.pak").write_bytes(b"other")
            russian("community")
            assert (data/"hi.pak").read_bytes()==(exe.parent/"hi.pak").read_bytes()==b"manual"
            assert not (data/"assets.pak").exists() and not (data/"ar.pak").exists()
            (exe.parent/"hi.pak").write_bytes(b"replacement")
            (exe.parent/"ur.pak").write_bytes(b"new")
            (data/"catherine-settings.ini").write_text("[Catherine]\nTextLanguage=ru\nCopyLanguagePacks=false\n")
            russian("community")
            assert not (data/"ur.pak").exists() and (data/"hi.pak").read_bytes()==b"manual"
            assert "CopyLanguagePacks=false" in (data/"catherine-settings.ini").read_text()
            for location in (data,exe.parent):
                legacy=location/"Russian.pak"
                legacy.touch()
                russian("legacy")
                legacy.unlink()
                russian("community")
        with tempfile.TemporaryDirectory(dir=OUT) as folder:
            folder=Path(folder)
            exe=folder/EXE.name
            shutil.copy2(EXE,exe)
            fonts=folder/"CathAssets/Fonts"
            fonts.mkdir(parents=True)
            shutil.copy2(BUILD/"CathAssets/Fonts/Chivo-Regular.ttf",fonts)
            with zipfile.ZipFile(ROOT/"Source/resources/Catherine-Languages.zip") as archive:
                archive.extractall(folder/"LanguagePacks")
            codes=["pt-BR","pt-PT","hi","ar","tr","bn","pa-Guru","es-MX","ur","ru"]
            for profile in (1,2):
                for code in codes:
                    (folder/"catherine-settings.ini").write_text("[Catherine]\nTextLanguage="+code+"\n")
                    subprocess.run([exe,"regional-community-"+str(profile)],cwd=folder,check=True,timeout=30)
        check("camera-save");check("camera-load")
        assert load()["Catherine"].getint("CameraPreset")==2
        assert load()["Catherine"].getint("P2CameraPreset")==1
        for value,expected in [(None,False),("true",True),("FALSE",False),("1",True),("0",False),("bad",False),("2",False)]:
            INI.write_text("[Catherine]\n"+("SkipStartupLogos="+value+"\n" if value is not None else ""))
            check("skip-startup-"+str(int(expected)))
            assert load()["Catherine"].getboolean("SkipStartupLogos")==expected
        for mode,text in [
            ("fps-default","[Catherine]\n"),
            ("fps-invalid","[Catherine]\n[FPSCounter]\nPosition=9\nSize=-1\nColor=oops\nFont=\n"),
            ("fps-custom","[Catherine]\n[FPSCounter]\nPosition=4\nSize=36\nColor=#00FFFF\nFont=Consolas\n")]:
            INI.write_text(text);check(mode)
            counter=load()["FPSCounter"]
            assert counter.getint("Position")== (4 if mode=="fps-custom"else 0)
            assert counter.get("Font")== ("Consolas"if mode=="fps-custom"else "Fraps")
        INI.write_text("[Catherine]\n")
        check("graphics-live-draft")
        for value,expected in [(None,1),(0,0),(1,1),("true",1),("FALSE",0),(2,1),(-1,1),("bad",1)]:
            INI.write_text("[Catherine]\n"+("DistortionFilter="+str(value)+"\n" if value is not None else ""))
            check("distortion-filter-"+str(expected));assert load()["Catherine"].getboolean("DistortionFilter")==bool(expected)
            assert "DistortionFilter: 1=original nightmare edge distortion" in INI.read_text()
            check("distortion-filter-"+str(expected))
        text=INI.read_text();INI.write_text("\n".join(line for line in text.splitlines() if not line.startswith("; DistortionFilter:"))+"\n")
        check("distortion-filter-1");assert "DistortionFilter:" in INI.read_text()
        for value,expected in [(None,0),(0,0),(1,1),("true",1),("false",0),(2,0),("bad",0)]:
            INI.write_text("[Catherine]\n"+("Supersampling="+str(value)+"\n" if value is not None else ""))
            check("supersampling-"+str(expected));assert load()["Catherine"].getboolean("Supersampling")==bool(expected)
            assert "Supersampling: 0=Off (default), 1=double internal width and height" in INI.read_text()
            check("supersampling-"+str(expected))
        for scale,shadow,expected in [(None,None,0),("Auto",1,0),("auto",1,0),(0,1,0),(25,0,25),(50,0,50),(100,1,100),(1,1,1),(-1,1,0),(101,1,0),("bad","bad",0)]:
            INI.write_text("[Catherine]\n"+"".join(str(key)+"="+str(value)+"\n" for key,value in [("DepthOfFieldScale",scale),("ShadowFiltering",shadow)] if value is not None))
            sf=1 if shadow is None or shadow=="bad" else shadow
            check(f"effect-quality-{expected}-{sf}")
            config=load()["Catherine"];assert config["DepthOfFieldScale"]==("Auto" if expected==0 else str(expected)) and config.getboolean("ShadowFiltering")==bool(sf)
            text=INI.read_text();assert all(key+":" in text for key in ["DepthOfFieldScale","ShadowFiltering","AnisotropicFiltering","AnisotropicFilteringLevel"])
            check(f"effect-quality-{expected}-{sf}")
        # Upgrade a complete older INI and repair missing quality explanations.
        text=INI.read_text();INI.write_text("\n".join(line for line in text.splitlines() if not line.startswith(("; DepthOfFieldScale:","; ShadowFiltering:","; AnisotropicFiltering:","; AnisotropicFilteringLevel:")))+"\n")
        check("effect-quality-0-1")
        assert all(key+":" in INI.read_text() for key in ["DepthOfFieldScale","ShadowFiltering","AnisotropicFiltering","AnisotropicFilteringLevel"])
        for mode,level,expected_mode,expected_level in [(None,None,1,16),(0,4,0,4),(1,2,1,2),(2,1,2,1),(2,8,2,8),(2,16,2,16),(2,32,2,32),(3,0,1,16),(-1,-5,1,16),("invalid","invalid",1,16)]:
            INI.write_text("[Catherine]\n"+("AnisotropicFiltering="+str(mode)+"\n" if mode is not None else "")+("AnisotropicFilteringLevel="+str(level)+"\n" if level is not None else ""))
            check(f"anisotropic-{expected_mode}-{expected_level}")
            config=load()["Catherine"];assert config.getint("AnisotropicFiltering")==expected_mode and config.getint("AnisotropicFilteringLevel")==expected_level
            assert "0=Off, 1=Auto (default), 2=use AnisotropicFilteringLevel" in INI.read_text()
            check(f"anisotropic-{expected_mode}-{expected_level}")
        for mode in [0,1,2,3,4,8,16]:
            INI.write_text("[Catherine]\nAntiAliasing="+str(mode)+"\n")
            check("quality-aa-"+str(mode));assert load()["Catherine"].getint("AntiAliasing")==mode
        INI.write_text("[Catherine]\n")
        check("pause-hud")
        assert load()["Catherine"].getint("AspectRatio")==0
        assert not load()["Catherine"].getboolean("BlackBarUltrawide")
        assert "0=Auto (default), 1=16:9, 2=21:9, 3=32:9" in INI.read_text()
        assert "BlackBarUltrawide: false (default)" in INI.read_text()
        # Existing keys still receive their explanations when an older INI lacks them.
        text=INI.read_text()
        INI.write_text("\n".join(line for line in text.splitlines() if not line.startswith(("; BlackBarUltrawide:","; AspectRatio:")))+"\n")
        check("cpu-skinning-startup")
        assert "BlackBarUltrawide: false (default)" in INI.read_text()
        assert "AspectRatio: 0=Auto (default)" in INI.read_text()
        for value, code in [(None,"en-US"),("en","en-US"),("FR","fr"),("de","de"),("it","it"),("es","es"),("invalid","en-US")]:
            INI.write_text("[Catherine]\n" + ("TextLanguage="+value+"\n" if value is not None else ""))
            check("text-language-"+code)
            assert load()["Catherine"]["TextLanguage"] == ("en" if code=="en-US" else code)
            check("text-language-"+code)
        for value, expected in [(None,8),("en",0),("fr",1),("ru",8)]:
            INI.write_text("[Catherine]\n"+("TextLanguage="+value+"\n" if value is not None else ""))
            check("russian-profile-"+str(expected))
            if value is None:assert "TextLanguage" not in load()["Catherine"]
            else:assert load()["Catherine"]["TextLanguage"]==value
        for value, mode in [("zh-TW","zh"),("ZH-tw","zh"),("ko","ko"),("KO","ko"),(None,"zh")]:
            INI.write_text("[Catherine]\n"+("TextLanguage="+value+"\n" if value is not None else ""))
            check("asian-profile-"+mode)
            assert load()["Catherine"]["TextLanguage"] == ("ko" if mode=="ko" else "zh-TW")
        INI.write_text("[Catherine]\nTextLanguage=en\n")
        check("japanese-profile")
        profile = json.loads((ROOT / "recomplauncher.json").read_text(encoding="utf-8"))
        [aspect] = [s for s in profile["settings"] if s["id"] == "aspect_ratio"]
        assert aspect["defaults"] == {"Catherine/AspectRatio": "0"}
        assert len(aspect["choices"]) == 4
        for expected, label in enumerate(("Auto", "16:9", "21:9", "32:9")):
            choice = aspect["choices"][expected]
            assert choice["label"].startswith(label)
            assert choice["set"] == {"Catherine/AspectRatio": str(expected)}
        for value, expected in [(None,0),("0",0),("Auto",0),("1",1),("2",2),("3",3),("4",0),("-1",0),("invalid",0)]:
            INI.write_text("[Catherine]\nBlackBarUltrawide=true\n" + ("AspectRatio="+value+"\n" if value is not None else ""))
            check("aspect-"+str(expected))
            assert load()["Catherine"].getint("AspectRatio")==expected
            assert load()["Catherine"].getboolean("BlackBarUltrawide")
            check("aspect-"+str(expected))

        for value, enabled in [(None, True), ("invalid", True), ("false", False), ("0", False), ("true", True), ("TRUE", True), ("1", True)]:
            INI.write_text("[Catherine]\n" + ("Fullscreen=" + value + "\n" if value is not None else ""))
            check("fullscreen-1" if enabled else "fullscreen-0")
            assert load()["Catherine"].getboolean("Fullscreen") == enabled
            check("fullscreen-1" if enabled else "fullscreen-0")
        for value, enabled in [(None, False), ("invalid", False), ("false", False), ("0", False), ("true", True), ("TRUE", True), ("1", True)]:
            INI.write_text("[Catherine]\nFullscreen=true\n"+("ExclusiveFullscreen="+value+"\n" if value is not None else ""))
            check("exclusive-fullscreen-1" if enabled else "exclusive-fullscreen-0")
            assert load()["Catherine"].getboolean("ExclusiveFullscreen")==enabled
            check("exclusive-fullscreen-1" if enabled else "exclusive-fullscreen-0")
        for value, enabled in [(None, False), ("invalid", False), ("false", False), ("0", False), ("true", True), ("TRUE", True), ("1", True)]:
            INI.write_text("[Catherine]\n" + ("BlackBarUltrawide=" + value + "\n" if value is not None else ""))
            check("black-bars-1" if enabled else "black-bars-0")
            assert load()["Catherine"].getboolean("BlackBarUltrawide") == enabled
            check("black-bars-1" if enabled else "black-bars-0")
        INI.write_text("[Catherine]\nFps=40\n", encoding="utf-8")
        check("fps-40")
        assert load()["Catherine"]["Fps"] == "40"
        check("fps-40")
        for value, enabled in [(None, False), ("invalid", False), ("false", False), ("0", False), ("true", True), ("TRUE", True), ("1", True)]:
            INI.write_text("[Catherine]\n" + ("devmenu=" + value + "\n" if value is not None else ""))
            check("dev-opt-in" if enabled else "dev-default-off")
            assert load()["Catherine"].getboolean("devmenu") == enabled
        for value, expected in (("", 0), ("Auto", 0), ("AUTO", 0), ("0", 0),
                                ("2048", 2048), ("4096", 4096), ("8192", 8192),
                                ("Original", 2048), ("invalid", 0), ("16384", 16384), ("-1", 0)):
            INI.write_text("[Catherine]\n" + ("ShadowResolution=" + value + "\n" if value else ""))
            check("shadow-resolution-" + str(expected))
            assert load()["Catherine"]["ShadowResolution"] == (str(expected) if expected else "Auto")
            check("shadow-resolution-" + str(expected))
        # An obsolete launcher key alone must never trigger a startup rewrite.
        manifest = (ROOT / 'recomplauncher.json').read_text(encoding='utf-8').lower()
        assert 'native_gpu_skinning' not in manifest and 'nativegpuskinning' not in manifest
        INI.write_text('[Catherine]\n');check('cpu-skinning-startup')
        defaults = INI.read_text()
        assert 'nativegpuskinning' not in defaults.lower()
        for old in ('true','false','1','0','invalid'):
            INI.write_text(defaults.replace('[Catherine]', '[Catherine]\nNativeGpuSkinning='+old+'\n; NativeGpuSkinning=false', 1))
            unchanged = INI.read_bytes()
            assert b'NativeGpuSkinning=' in unchanged
            check('cpu-skinning-startup')
            assert INI.read_bytes() == unchanged
            check('cpu-skinning')
            assert 'nativegpuskinning' not in INI.read_text().lower()
        INI.write_text('[Catherine]\n');check('cpu-skinning-startup')
        text=INI.read_text()+'\n; personal note kept on launch\n';INI.write_text(text);unchanged=INI.read_bytes()
        check('cpu-skinning-startup');assert INI.read_bytes()==unchanged
        check("upscale-policy")
        for value in range(5):
            INI.write_text(f"[Catherine]\nInternalUpscaling={value}\n")
            check(f"upscale-{value}")
            assert load()["Catherine"].getint("InternalUpscaling") == value
            assert "; 2=1920x1080, 3=2560x1440, 4=3840x2160" in INI.read_text()
            check(f"upscale-{value}")
        for invalid in ("oops", "-1", "5"):
            INI.write_text(f"[Catherine]\nInternalUpscaling={invalid}\n")
            check("upscale-1")
        for value in (False, True):
            INI.write_text(f"[Catherine]\nAltBuildMode={str(value).upper()}\n")
            check(f"storage-{int(value)}")
            assert load()["Catherine"].getboolean("AltBuildMode") == value
            check(f"storage-{int(value)}")
        for vsync in (False, True):
            for triple in (False, True):
                INI.write_text(f"[Catherine]\nVSync={str(vsync).upper()}\nTripleBuffering={int(triple)}\n")
                mode = f"presentation-{int(vsync)}{int(triple)}"
                check(mode)
                config = load()["Catherine"]
                assert config.getboolean("VSync") == vsync
                assert config.getboolean("TripleBuffering") == triple
                check(mode)
        INI.write_text("[Catherine]\n")
        check("presentation-00")
        check("cursor-policy")
        for version in range(1, 7):
            encoding = "utf-16" if version == 5 else "utf-8"
            INI.write_text(f"[Catherine]\nVersion={version}\nBindings=FEDCBA9876543210\nP2Bindings=FEDCBA9876543210\n", encoding=encoding)
            check("check-pre6" if version < 6 else "check-v6")
            assert load()["Catherine"]["Version"] == "7"

        keys = [32,16,90,17,67,86,9,69,81,256,27,8,65,87,68,83,74,73,76,75,1,2,37,38,39,40,13]
        one, two = keys.copy(), keys.copy()
        one[0], one[7], one[8] = 91, 82, 87
        one[12:16] = map(ord, "SEFD")
        one[16] = 0
        two[17] = 303
        two[2] = ord("T")
        two[12:16] = (37,38,39,40)
        def packed(values): return "".join(f"{n:04X}" for n in values)
        INI.write_text(f"""[cAtHeRiNe]
Version=6
DeVmEnU=FaLsE
Fps=120
Fullscreen=1
WindowHeight=1440
AntiAliasing=4
MovieInterpolation=240
ButtonPrompts=3
Bindings=FEDCBA9876543021
P2Bindings=FEDCBA9876543210
MovementPreset=1
SwapSticks=1
P2MovementPreset=2
P2SwapSticks=1
Keyboard={packed(one)}
P2Keyboard={packed(two)}
P1Device=keyboard
P2Device=qa:Pad 2
""")
        check("check-migration")
        config = load()
        assert config["Player1.Keyboard"]["Grab"] == "VK91"
        assert config["Player2.Keyboard"]["Phone"] == "T"
        assert config["Game"]["Brightness"] == "80" and config["Game"]["Subtitles"] == "false"
        before = INI.read_bytes()
        check("check-roundtrip")
        assert before == INI.read_bytes()
        check("check-roundtrip")

        INI.write_text("""[Catherine]
Version=7
Fps=oops
VSync=invalid
TripleBuffering=invalid
AltBuildMode=invalid
devmenu=invalid
P1Device=none
P2Device=auto
Unrecognized=foo
[Player1.Keyboard]
Grab=missing-key
[Player2.Keyboard]
Grab=B
[Player1.Gamepad]
Pause=Triangle
[gAMe]
Brightness=200
vOiCeLaNgUaGe=1
""")
        check("check-invalid")
        INI.write_text(INI.read_text(encoding="utf-8") +
                       "\n[Progress]\nBabelIntroSeen=true\nColosseumIntroSeen=true\nJokerIntroSeen=true\n",
                       encoding="utf-8")
        check("intro-legacy")
        assert "Progress" not in load()
        check("intro-native")
        assert "Progress" not in load()


        if all(name in protected for name in ("save.dat", "catherine-settings.ini")):
            # Exercise the actual installation's effective values without writing to it.
            (OUT / "installed.original.ini").write_bytes(protected["catherine-settings.ini"])
            INI.write_bytes(protected["catherine-settings.ini"])
            system = protected["save.dat"][0xc8000:0xc8000+0x9810]
            assert len(system) == 0x9810
            (OUT / "legacy-system.bin").write_bytes(system)
            check("migrate-install-copy")
            shutil.copyfile(INI, OUT / "installed.migrated.ini")
        else:
            print("Private installation migration skipped: no local game save/settings; synthetic migration checks still run.")
        # Launcher-managed settings must never rewrite the adjacent ordinary INI.
        ordinary_ini = INI.read_bytes()
        with tempfile.TemporaryDirectory(prefix="launcher data café ", dir=OUT) as directory:
            data_ini = Path(directory) / "catherine-settings.ini"
            data_ini.write_text("[Catherine]\nNativeGpuSkinning=false\nInternalUpscaling=4\n", encoding="utf-8")
            environment = dict(os.environ, RECOMPLAUNCHER_DATA=directory)
            for mode in ("cpu-skinning", "upscale-4"):
                subprocess.run([str(EXE), mode], cwd=OUT, env=environment, check=True, timeout=15)
            assert "NativeGpuSkinning" not in data_ini.read_text(encoding="utf-8")
            assert INI.read_bytes() == ordinary_ini
        print("Launcher data path keeps settings isolated, including Unicode and spaces.")
    finally:
        EXE.unlink(missing_ok=True)
        assert all((BUILD / k).read_bytes() == v for k,v in protected.items())
    print("Versions 1-7, both input profiles, native settings, locked campaign choices, invalid INI checks passed.")

if __name__ == "__main__":
    main()
