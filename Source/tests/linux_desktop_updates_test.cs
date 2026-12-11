using Catherine.AssetSetup;
using System.Diagnostics;

static class Test
{
 static void Main()
 {
  string root=Path.Combine(Path.GetTempPath(),"catherine-update-ui-"+Guid.NewGuid().ToString("N"));Directory.CreateDirectory(root);
  try
  {
   string pack=Path.Combine(root,"assets.pak");File.WriteAllText(pack,"fixture");
   foreach(string mode in new[]{"fast","skip","failure","no","yes"})
   {
    GameUpdater.Mode=mode;GameUpdater.Applied=false;
    Console.SetIn(new StringReader(mode=="skip"?"skip\n":mode=="yes"?"yes\n":mode=="no"?"no\n":"play\n"));
    using var output=new StringWriter();Console.SetOut(output);using var cancel=new CancellationTokenSource();
    var watch=Stopwatch.StartNew();int code=new DesktopSetup(root,pack,new LinuxSetupDialogs(),cancel).Run("2.0");string text=output.ToString();
    if(mode=="fast"&&text.Length!=0)throw new Exception("Fast check revealed a window");
    if(mode=="skip"&&(!text.Contains("V\t5\t")||watch.ElapsedMilliseconds>2200))throw new Exception("Slow-check Skip failed");
    if(mode=="failure"&&!text.Contains("V\t6\t"))throw new Exception("Failure prompt missing");
    if((mode is "yes" or "no")&&!text.Contains("V\t7\t"))throw new Exception("Confirmation missing");
    if(GameUpdater.Applied!=(mode=="yes")||code!=(mode=="yes"?4:0))throw new Exception("Update decision/restart mismatch");
   }
  }
  finally{Directory.Delete(root,true);}
  Console.SetOut(new StreamWriter(Console.OpenStandardOutput()){AutoFlush=true});Console.WriteLine("PASS Linux update UI: invisible fast checks, delayed Skip, failure, No and Yes/restart; offline fixtures");
 }
}

namespace Catherine.AssetSetup
{
 sealed record ProgressState(string Stage,string Detail,double Fraction);
 sealed class LinuxSetupDialogs {public void Report(ProgressState p){} public string? PickFile(string title)=>null;public string? PickDirectory()=>null;}
 sealed class GameUpdater:IDisposable
 {
  public static string Mode="";public static bool Applied;readonly CancellationToken token;
  public string Version=>"v3.0";
  public GameUpdater(string root,string exe,Action<ProgressState> report,CancellationToken token){this.token=token;}
  public bool Check(string version){if(Mode=="skip")Task.Delay(10000,token).GetAwaiter().GetResult();if(Mode=="failure")throw new IOException("Offline fixture");return Mode is "no" or "yes";}
  public void DownloadAndApply(bool restart){Applied=true;}public void Dispose(){}
 }
 sealed class AssetManifest {public string Locale=>"western";public static AssetManifest Load(string p)=>new();}
 static class AssetProfiles {public static string Manifest(string locale)=>"fixture";public static string ManifestPath(string root,string pack)=>"fixture";}
 sealed class ContainerSource:IDisposable {public bool Ready=>true;public bool SupportsUpdate=>true;public AssetManifest Profile=>new();public ContainerSource(string root,string keys){}public void ScanGame(string path,CancellationToken token){}public void ScanUpdate(string path,CancellationToken token){}public void Dispose(){}}
 sealed record SourceCandidate(string Folder,string Locale);
 sealed record SourceSearchResult(List<SourceCandidate> Candidates,List<string> Problems);
 static class SourceDiscovery {public static string Normalize(string p)=>p;public static List<string> FindRoots(string path,Action<ProgressState> report,CancellationToken token)=>new();public static SourceSearchResult CheckCandidates(string root,IReadOnlyList<string> paths,Action<ProgressState> report,CancellationToken token,bool verifyContents)=>new(new(),new());}
 static class KeyFileNames {public static string Primary=>"fixture.keys";}
 sealed class Installer {public Installer(string root,string pack,bool headless,Action<ProgressState> report,Func<bool,string?> select,Action<string> log,CancellationToken token,bool packed,AssetManifest? profile){}public void EnsureShaders(){}public void RunContainer(ContainerSource c){}public void RunExtracted(string folder){}}
}
