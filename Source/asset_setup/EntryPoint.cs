using System.Security.Cryptography;
using System.Text.Json;
namespace Catherine.AssetSetup;
static class EntryPoint {
 [STAThread] public static int Main(string[] args){
  string errorRoot=AppContext.BaseDirectory;
  try{
   if(args.Length>0&&args[0]=="--translate"){
    SpirvSanitizer.PrepareTools();var(binary,resources,stage)=Shaders.Translate(File.ReadAllBytes(args[1]),File.ReadAllBytes(args[2]));File.WriteAllBytes(args[3]+".spv",binary);File.WriteAllText(args[3]+".resources",resources);return 0;
   }
   string Opt(string name,string fallback){int at=Array.IndexOf(args,name);return at>=0&&at+1<args.Length?args[at+1]:fallback;}
   string root=Path.GetFullPath(Opt("--root",AppContext.BaseDirectory)),pack=Path.GetFullPath(Opt("--pack",Path.Combine(root,"assets.pak")));errorRoot=root;bool hidden=args.Contains("--headless"),forcePacked=args.Contains("--packed"),launcher=args.Contains("--launcher-progress");var sources=new List<string>();for(int i=0;i<args.Length-1;i++)if(args[i]=="--scan")sources.Add(args[++i]);
   if(File.Exists(pack)&&!args.Contains("--scan-only")){
    PackageUpdate.Recover(pack);
    // Existing packages need neither original-file lists nor installation UI.
    // The native reader checks the directory and CRCs as content is read.
    string manifestPath=AssetProfiles.ManifestPath(root,pack);
    AssetManifest? installed=File.Exists(manifestPath)?AssetManifest.Load(manifestPath):null;bool needsShaders;
    using(var archive=System.IO.Compression.ZipFile.OpenRead(pack)){
     needsShaders=archive.GetEntry("spirv/results.tsv") is not {Length:>0} || installed!=null&&installed.Shaders.Any(s=>archive.GetEntry("spirv/"+s.Hash+".spv") is not {Length:>0});
    }
    if(needsShaders)new Installer(root,pack,true,p=>{if(launcher)LauncherProgress.Report(p);},_=>null,_=>{},CancellationToken.None,true,installed??AssetManifest.Load(manifestPath)).EnsureShaders();
    return 0;
   }
   if(args.Contains("--container-game")){
    if(launcher)LauncherProgress.Report(new("Opening game container","Checking the selected base game",0));
    using var container=new ContainerSource(root,Opt("--keys",""));
    container.ScanGame(Opt("--container-game",""),CancellationToken.None);
    if(args.Contains("--container-update"))container.ScanUpdate(Opt("--container-update",""),CancellationToken.None);
    File.WriteAllText(Path.Combine(root,"container-probe.txt"),$"Region: {container.Profile!.Locale}\nReady: {container.Ready}\n");
    if(args.Contains("--container-probe"))return 0;
    using var importLock=new FileStream(pack+".setup-lock",FileMode.OpenOrCreate,FileAccess.ReadWrite,FileShare.None);
    long previousProgress=0;
    void ContainerProgress(ProgressState p){long now=Environment.TickCount64;if(launcher&&(now-previousProgress>=100||p.Fraction>=1)){LauncherProgress.Report(LauncherProgress.ContainerState(p));previousProgress=now;}}
    new Installer(root,pack,true,ContainerProgress,_=>null,_=>{},CancellationToken.None,true,container.Profile).RunContainer(container);
    if(launcher)LauncherProgress.Report(new("Assets ready","The game can now launch",1));return 0;
   }
   AssetManifest? detected=AssetProfiles.DetectSources(root,sources,CancellationToken.None);
   if(detected?.Locale=="ru"&&pack.Equals(Path.Combine(root,"assets.pak"),StringComparison.OrdinalIgnoreCase))pack=Path.Combine(root,"assets-russian.pak");
   if(detected is not null&&File.Exists(pack)){
    var existing=AssetManifest.Load(AssetProfiles.ManifestPath(root,pack));
    if(existing.Locale!=detected.Locale){
     if(!pack.Equals(Path.Combine(root,"assets.pak"),StringComparison.OrdinalIgnoreCase))throw new InvalidDataException("These source files belong to another game version. Use --prepare to build it separately, or launch its --profile.");
     string selected=Path.Combine(root,AssetProfiles.Folder(detected.Locale));Directory.CreateDirectory(selected);
     foreach(string resource in AssetProfiles.Manifests.Append("assets-profiles.json"))File.Copy(Path.Combine(root,resource),Path.Combine(selected,resource),true);
     root=selected;errorRoot=root;pack=Path.Combine(root,AssetProfiles.Package(detected.Locale));
    }
    File.WriteAllText(Path.Combine(root,"assets-detected.json"),JsonSerializer.Serialize(new{Profile=AssetProfiles.Id(detected.Locale),Package=pack,Detection="small source fingerprints"}));
   }
   void Log(string message){File.AppendAllText(Path.Combine(root,"assets-setup.log"),DateTime.UtcNow.ToString("O")+" "+message+Environment.NewLine);}
   if(!File.Exists(AssetProfiles.ManifestPath(root,pack))){if((!forcePacked&&AssetStorageSettings.FolderMode(root))||!File.Exists(pack))throw new FileNotFoundException("Missing assets-required.json beside Catherine.exe. Restore the required-files list before installing game assets.");string warning="Cannot verify assets.pak: assets-required.json is missing. Catherine will try to launch anyway.";Log(warning);if(!hidden)MessageBox.Show(warning,"Catherine asset verification",MessageBoxButtons.OK,MessageBoxIcon.Warning);return 0;}
   using var setupLock=new FileStream(pack+".setup-lock",FileMode.OpenOrCreate,FileAccess.ReadWrite,FileShare.None);
   PackageUpdate.Recover(pack);
   if((forcePacked||!AssetStorageSettings.FolderMode(root))&&File.Exists(pack)&&PackageVerification.TryReuse(root,pack,AssetManifest.Load(AssetProfiles.ManifestPath(root,pack)))){if(launcher)Console.WriteLine("progress 1 Assets already prepared");return 0;}
   if(hidden){long last=0;string lastStage="";new Installer(root,pack,true,p=>{long now=Environment.TickCount64;if(p.Stage!=lastStage||now-last>=100||p.Fraction>=1){File.WriteAllText(Path.Combine(root,"assets-progress.json"),JsonSerializer.Serialize(p));if(launcher)LauncherProgress.Report(p);last=now;lastStage=p.Stage;}},_=>null,Log,CancellationToken.None,forcePacked,detected?.SourceComplete==true||detected?.Locale=="ru"?detected:null).Run(sources,args.Contains("--scan-only"));if(launcher)Console.WriteLine("progress 1 Assets ready");return 0;}
   ApplicationConfiguration.Initialize();using var form=new SetupWindow(root,pack,sources,args.Contains("--scan-only"),forcePacked,detected?.SourceComplete==true||detected?.Locale=="ru"?detected:null);Application.Run(form);return form.Result;
  }catch(OperationCanceledException){return 2;}catch(Exception e){if(args.Contains("--headless"))Console.Error.WriteLine(e.GetBaseException().Message);File.AppendAllText(Path.Combine(errorRoot,"assets-errors.log"),DateTime.UtcNow+" "+e+Environment.NewLine);return 1;}
 }
}
