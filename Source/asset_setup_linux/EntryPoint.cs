using System.ComponentModel;
using System.Diagnostics;

namespace Catherine.AssetSetup;

static class EntryPoint
{
    static int Main(string[] args)
    {
        var root = Path.GetFullPath(Path.Combine(AppContext.BaseDirectory, ".."));
        string? requestedPack = null, updateVersion=null, updateRoot=null;
        string? containerGame=null,containerUpdate=null,keys=null;
        var sources = new List<string>();
        int languageMask = -1;
        bool headless = false, scanOnly = false, nativeProgress = false, launcher = false, packed = false;
        LinuxSetupDialogs? dialogs = null;
        using var cancellation = new CancellationTokenSource();
        Console.CancelKeyPress += (_, e) => { e.Cancel = true; cancellation.Cancel(); };
        try
        {
            if (args.Length == 4 && args[0] == "--translate")
            {
                headless = true;
                SpirvSanitizer.PrepareTools();
                var (binary, resources, _) = Shaders.Translate(File.ReadAllBytes(args[1]), File.ReadAllBytes(args[2]));
                File.WriteAllBytes(args[3] + ".spv", binary);
                File.WriteAllText(args[3] + ".resources", resources);
                return 0;
            }
            for (int i = 0; i < args.Length; i++)
                switch (args[i])
                {
                    case "--update-root" when i+1<args.Length: updateRoot=Path.GetFullPath(args[++i]);break;
                    case "--update-version" when i+1<args.Length: updateVersion=args[++i];break;
                    case "--root" when i + 1 < args.Length:
                        root = Path.GetFullPath(args[++i]); break;
                    case "--pack" when i + 1 < args.Length:
                        requestedPack = Path.GetFullPath(args[++i]); break;
                    case "--scan" when i + 1 < args.Length:
                        sources.Add(Path.GetFullPath(args[++i])); break;
                    case "--container-game" when i + 1 < args.Length:
                        containerGame=Path.GetFullPath(args[++i]);break;
                    case "--container-update" when i + 1 < args.Length:
                        containerUpdate=Path.GetFullPath(args[++i]);break;
                    case "--keys" when i + 1 < args.Length:
                        keys=Path.GetFullPath(args[++i]);break;
                    case "--language-mask" when i+1<args.Length: languageMask=int.Parse(args[++i]);break;
                    case "--launcher-progress":
                        launcher = true; break;
                    case "--packed":
                        packed = true; break;
                    case "--headless":
                        headless = true; break;
                    case "--native-progress":
                        nativeProgress = true; break;
                    case "--scan-only":
                        scanOnly = true; break;
                    default:
                        throw new ArgumentException("Usage: CatherineAssetSetup [--root DIR] [--pack FILE] [--scan DIR]... [--headless] [--scan-only]");
                }

            updateRoot ??= root;
            var pack = requestedPack ?? Path.Combine(root, "assets.pak");
            dialogs = new LinuxSetupDialogs(root, headless, nativeProgress, cancellation);
            if(updateVersion!=null&&!headless&&!nativeProgress){
                using var updater=new GameUpdater(updateRoot,Path.Combine(updateRoot,"catherine"),dialogs.Report,cancellation.Token);
                bool available=false;
                try{available=updater.Check(updateVersion);}catch(Exception e)when(e is not OperationCanceledException){Console.Error.WriteLine("Update check skipped: "+e.Message);}
                string decision=available?dialogs.ConfirmUpdate(updater):"";
                if(decision=="skip-version")updater.SkipVersion();
                if(decision=="yes"){
                    try{updater.DownloadAndApply(false);return 4;}
                    catch(Exception e)when(e is not OperationCanceledException){dialogs.Error("The update could not be installed. Your existing game is retained.\n"+e.Message);}
                }
            }
            InstallResource(Path.Combine(root, "assets-required.json"), "Catherine.AssetSetup.Manifest");
            InstallResource(Path.Combine(root, "assets-required-jpn.json"), "Catherine.AssetSetup.JapaneseManifest");
            InstallResource(Path.Combine(root, "assets-required-asian.json"), "Catherine.AssetSetup.AsianManifest");
            InstallResource(Path.Combine(root, "assets-required-russian.json"), "Catherine.AssetSetup.RussianManifest");
            InstallResource(Path.Combine(root, "assets-profiles.json"), "Catherine.AssetSetup.Profiles");
            if(nativeProgress&&!headless)return new DesktopSetup(root,pack,dialogs,cancellation).Run(updateVersion,updateRoot);
            AssetManifest? detected = File.Exists(pack)?AssetManifest.Load(AssetProfiles.ManifestPath(root,pack)):containerGame==null?AssetProfiles.DetectSources(root,sources,cancellation.Token):null;
            if(detected?.Locale=="ru"&&pack==Path.Combine(root,"assets.pak"))pack=Path.Combine(root,"assets-russian.pak");
            if (detected is not null && File.Exists(pack))
            {
                var existing = AssetManifest.Load(AssetProfiles.ManifestPath(root, pack));
                if (existing.Locale != detected.Locale)
                {
                    if (pack != Path.Combine(root, "assets.pak"))
                        throw new InvalidDataException("These source files belong to another game version. Use --prepare to build it separately, or launch its --profile.");
                    string selected = Path.Combine(root, AssetProfiles.Folder(detected.Locale));
                    Directory.CreateDirectory(selected);
                    foreach (string resource in AssetProfiles.Manifests.Append("assets-profiles.json"))
                        File.Copy(Path.Combine(root, resource), Path.Combine(selected, resource), true);
                    root = selected;
                    pack = Path.Combine(root, AssetProfiles.Package(detected.Locale));
                }
            }
            using var setupLock = new FileStream(pack + ".setup-lock", FileMode.OpenOrCreate, FileAccess.ReadWrite, FileShare.None);
            string lastStage = "";
            long lastUpdate = 0;
            void Report(ProgressState progress)
            {
                long now = Environment.TickCount64;
                if (progress.Stage == lastStage && now - lastUpdate < 500 && progress.Fraction < 1) return;
                lastStage = progress.Stage;
                lastUpdate = now;
                if (launcher) {
                    var state = containerGame!=null?LauncherProgress.ContainerState(progress):progress;
                    LauncherProgress.Report(state);
                }
                else dialogs.Report(progress);
            }
            void Log(string text)
            {
                File.AppendAllText(Path.Combine(root, "assets-setup.log"), $"{DateTime.UtcNow:O} {text}\n");
                Console.Error.WriteLine(text);
                dialogs.Notice(text);
            }

            if(File.Exists(pack)&&!scanOnly)
                new Installer(root,pack,true,Report,_=>null,Log,cancellation.Token,true,detected).EnsureShaders();
            else if(containerGame!=null)
            {
                using var container=new ContainerSource(root,keys??"");
                container.ScanGame(containerGame,cancellation.Token);
                if(!string.IsNullOrEmpty(containerUpdate))container.ScanUpdate(containerUpdate,cancellation.Token);
                new Installer(root,pack,true,Report,_=>null,Log,cancellation.Token,true,container.Profile).RunContainer(container);
            }
            else new Installer(root, pack, headless, Report, dialogs.Select, Log, cancellation.Token, packed, detected?.SourceComplete==true||detected?.Locale=="ru"?detected:null).Run(sources, scanOnly);
            if (launcher && !scanOnly && languageMask >= 0) LanguageBundle.Apply(updateRoot,root,languageMask,cancellation.Token);
            if (launcher) Console.WriteLine("progress 1 Assets ready");
            return 0;
        }
        catch (OperationCanceledException) { return 2; }
        catch (Exception e)
        {
            string log = Path.Combine(root, "assets-errors.log");
            try { File.AppendAllText(log, $"{DateTime.UtcNow:O} {e}\n"); }
            catch (IOException) { }
            catch (UnauthorizedAccessException) { }
            string message = $"{e.GetBaseException().Message}\n\nDetails: {log}";
            Console.Error.WriteLine(message);
            dialogs ??= new LinuxSetupDialogs(root, headless, nativeProgress, cancellation);
            return dialogs.Error(message) || headless ? 1 : 3;
        }
    }

    internal static void InstallResource(string path, string resource)
    {
        if (File.Exists(path)) return;
        string temporary = Path.Combine(Path.GetDirectoryName(path)!, Path.GetRandomFileName());
        try
        {
            using var manifest = typeof(EntryPoint).Assembly.GetManifestResourceStream(resource)!;
            using (var output = new FileStream(temporary, FileMode.CreateNew, FileAccess.Write))
                manifest.CopyTo(output);
            try { File.Move(temporary, path); }
            catch (IOException) when (File.Exists(path)) { }
        }
        finally { File.Delete(temporary); }
    }

}

sealed class LinuxSetupDialogs
{
    readonly bool kde;
    readonly string? picker;
    readonly string icon;
    readonly CancellationTokenSource cancellation;
    readonly bool nativeProgress;
    readonly int[] selections = new int[2];
    string? scanError;

    public LinuxSetupDialogs(string root, bool headless, bool nativeProgress, CancellationTokenSource cancellation)
    {
        this.cancellation = cancellation;
        this.nativeProgress = nativeProgress;
        icon = Path.Combine(root, "catherine.png");
        if (headless || (Environment.GetEnvironmentVariable("DISPLAY") == null &&
                         Environment.GetEnvironmentVariable("WAYLAND_DISPLAY") == null)) return;
        kde = Available("kdialog");
        picker = kde ? "kdialog" : Available("zenity") ? "zenity" : null;
        if (picker != null && !File.Exists(icon))
        {
            var work = Path.Combine(root, "assets-setup-work");
            icon = Path.Combine(work, "catherine.ico");
            try
            {
                Directory.CreateDirectory(work);
                EntryPoint.InstallResource(icon, "Catherine.AssetSetup.GameIcon");
            }
            catch (IOException) { }
            catch (UnauthorizedAccessException) { }
        }
    }

    static bool Available(string command) =>
        (Environment.GetEnvironmentVariable("PATH") ?? "").Split(Path.PathSeparator)
            .Any(dir => dir.Length > 0 && File.Exists(Path.Combine(dir, command)));

    (int Status, string Output) Run(string command, params string[] args)
    {
        var start = new ProcessStartInfo(command) { UseShellExecute = false, RedirectStandardOutput = true };
        foreach (string arg in args) start.ArgumentList.Add(arg);
        try
        {
            using var process = Process.Start(start)!;
            using var registration = cancellation.Token.Register(() =>
            {
                try { if (!process.HasExited) process.Kill(); }
                catch (InvalidOperationException) { }
                catch (Win32Exception) { }
            });
            string output = process.StandardOutput.ReadToEnd();
            process.WaitForExit();
            cancellation.Token.ThrowIfCancellationRequested();
            return (process.ExitCode, output.TrimEnd('\r', '\n'));
        }
        catch (Win32Exception) { return (-1, ""); }
    }

    public string? PickDirectory()=>Pick("Select your extracted game files",true);
    public string? PickFile(string title)=>Pick(title,false);
    string? Pick(string title,bool directory)
    {
        if(picker==null)throw new IOException("Install kdialog or zenity to select files.");
        var result=kde?Run(picker,"--icon",icon,"--title",title,directory?"--getexistingdirectory":"--getopenfilename",Environment.GetFolderPath(Environment.SpecialFolder.UserProfile)):
            directory?Run(picker,"--file-selection","--directory","--title="+title):Run(picker,"--file-selection","--title="+title);
        return result.Status==0&&result.Output.Length>0?result.Output:null;
    }

    public string? Select(bool update)
    {
        string title = update ? "Select the extracted 1.0.1 or 1.0.1a update" : "Select the extracted Switch game files";
        while (true)
        {
            if (nativeProgress)
            {
                string prompt = update
                    ? "Select your extracted update files, please prepare your game and update files together or it may fail."
                    : "Select your extracted game files. The game version is detected automatically.";
                string detail = scanError ?? (selections[update ? 1 : 0] > 0
                    ? "Some required files are still missing. Open another folder to continue." : "");
                Console.Out.WriteLine($"Q\t0\t{Clean(prompt)}\t{Clean(detail)}");
                Console.Out.Flush();
                // The native setup window owns the Select Folder button. Do not
                // open a picker until the user explicitly presses it.
                string? command = Console.In.ReadLineAsync(cancellation.Token).AsTask()
                    .WaitAsync(cancellation.Token).GetAwaiter().GetResult();
                if (command != "select") return null;
            }
            if (picker == null)
            {
                if (Console.IsInputRedirected)
                    throw new InvalidOperationException("Install kdialog or zenity, or run the asset installer from a terminal with --scan DIR.");
                Console.Error.WriteLine(title + " (empty to cancel):");
                return Console.ReadLine() is { Length: > 0 } path ? path : null;
            }
            var result = kde
                ? Run(picker, "--icon", icon, "--title", title, "--getexistingdirectory", Environment.GetFolderPath(Environment.SpecialFolder.UserProfile))
                : Run(picker, "--file-selection", "--directory", "--title=" + title);
            if (result.Status == 0 && result.Output.Length != 0)
            {
                selections[update ? 1 : 0]++;
                scanError = null;
                return result.Output;
            }
            // Cancelling the picker returns to setup, just as on Windows.
            if (!nativeProgress) return null;
            cancellation.Token.ThrowIfCancellationRequested();
        }
    }

    public void Notice(string text)
    {
        if (text.StartsWith("Could not scan the selected folder.", StringComparison.Ordinal)) scanError = text;
    }

    static string Clean(string value) => value.Replace('\r', ' ').Replace('\n', ' ').Replace('\t', ' ');

    void Send(int percent, string stage, string detail)
    {
        if (!nativeProgress) return;
        Console.Out.WriteLine($"P\t{percent}\t{Clean(stage)}\t{Clean(detail)}");
        Console.Out.Flush();
    }

    public void Report(ProgressState progress)
    {
        Console.Error.WriteLine($"{progress.Stage}: {progress.Detail}");
        Send((int)(progress.Fraction * 100), progress.Stage, progress.Detail);
    }

    public string ConfirmUpdate(GameUpdater updater){
        string prompt=$"Update to {updater.Version}? Skip hides this version until the next release.";
        string text=System.Security.SecurityElement.Escape(prompt+"\n\n"+updater.Notes);
        if(kde){
            var answer=Run("kdialog","--title","Catherine update","--menu",text,"yes","Yes","skip-version","Skip");
            return answer.Status==0?answer.Output:"";
        }
        if(picker==null)return "";
        var result=Run(picker,"--question","--title=Catherine update","--width=600","--ok-label=Yes","--cancel-label=Close","--extra-button=Skip","--text="+text);
        return result.Output=="Skip"?"skip-version":result.Status==0?"yes":"";
    }
    public bool Error(string message)
    {
        if (kde)
            return Run("kdialog", "--icon", icon, "--title", "Catherine asset setup failed", "--error", message).Status == 0;
        return picker != null &&
            Run(picker, "--error", "--title=Catherine asset setup failed", "--text=" + message).Status == 0;
    }

}
