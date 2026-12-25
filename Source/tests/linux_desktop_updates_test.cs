using Catherine.AssetSetup;
using System.Diagnostics;
using System.Net;
using System.Net.Http;

static class Test
{
 static void Main()
 {
  string root=Path.Combine(Path.GetTempPath(),"catherine-update-ui-"+Guid.NewGuid().ToString("N"));Directory.CreateDirectory(root);
  try
  {
   foreach (string mode in new[]{"success","offline","corrupt","timeout","cancel"}) {
    string download=Directory.CreateDirectory(Path.Combine(root,mode)).FullName;
    using var client=new HttpClient(new BundleHandler(mode));
    if(mode=="cancel") {
     try { LanguageBundle.Prepare(download,new CancellationToken(true),client);throw new Exception("Ignored download cancellation"); }
     catch(OperationCanceledException) { }
     continue;
    }
    bool ready=LanguageBundle.Prepare(download,default,client);
    if(ready!=(mode=="success") || LanguageBundle.Available(download)!=ready ||
       Directory.GetFiles(download,"*.download").Length!=0)throw new Exception("Download case failed: "+mode);
    if(mode=="success") {
     LanguageBundle.Apply(download,Path.Combine(download,"data"),1,default);
     if(!File.Exists(Path.Combine(download,"data","LanguagePacks","pt-BR.pak")))throw new Exception("Downloaded pack not installed");
    }
   }
   string data=Directory.CreateDirectory(Path.Combine(root,"recompdata")).FullName;
   string bundle=Path.Combine(root,LanguageBundle.Name);
   string fixture=Path.Combine("Source","resources",LanguageBundle.Name);
   string langs=Directory.CreateDirectory(Path.Combine(data,"LanguagePacks")).FullName;
   File.WriteAllText(Path.Combine(data,"Russian.pak"),"legacy");
   File.WriteAllText(Path.Combine(langs,"ar.pak"),"custom");
   File.Copy(fixture,bundle);
   foreach (string script in new[]{"containers\npath0\tkeys\npath1\tgame\ninstall\nback\ninstall\nfinish513\n","folders\nselect\nback\nselect\nfinish8\n","folders\nselect\nfinish0\n"}) {
    Console.SetIn(new StringReader(script));
    using var output=new StringWriter(); Console.SetOut(output);
    using var cancel=new CancellationTokenSource();
    int status=new DesktopSetup(data,Path.Combine(data,"assets.pak"),new LinuxSetupDialogs(),cancel).Run(null,root);
    if(status!=0 || !output.ToString().Contains("V\t9\t") || !File.ReadAllBytes(bundle).SequenceEqual(File.ReadAllBytes(fixture)))throw new Exception("Language page or archive retention failed");
    if(script.Contains("513") && (!File.Exists(Path.Combine(langs,"pt-BR.pak"))||!File.Exists(Path.Combine(langs,"ru.pak"))))throw new Exception("Missing selection");
    if(File.ReadAllText(Path.Combine(langs,"ar.pak"))!="custom" || File.ReadAllText(Path.Combine(data,"Russian.pak"))!="legacy" || Directory.GetFiles(langs).Length!=3)throw new Exception("Wrong language files");
   }
   try { LanguageBundle.Apply(root,data,1023,new CancellationToken(true));throw new Exception("Ignored cancellation"); } catch(OperationCanceledException){}
   if(!File.Exists(bundle))throw new Exception("Cancelled cleanup");
   LanguageBundle.Apply(root,data,1023,default);
   if(Directory.GetFiles(langs).Length!=10 || !File.Exists(bundle))throw new Exception("Cannot reuse language bundle");
   File.WriteAllText(bundle,"invalid");
   LanguageBundle.Apply(root,data,0,default);
   try { LanguageBundle.Apply(root,data,1,default);throw new Exception("Accepted corrupted archive"); } catch(InvalidDataException){}
   if(!File.Exists(bundle))throw new Exception("Deleted unrelated file");
   GameUpdater.ExpectedRoot=root;
   string pack=Path.Combine(data,"assets.pak");File.WriteAllText(pack,"fixture");
   foreach(string mode in new[]{"fast","skip","failure","no","skip-version","yes"})
   {
    GameUpdater.Mode=mode;GameUpdater.Applied=GameUpdater.Skipped=false;
    Console.SetIn(new StringReader(mode=="skip"?"skip\n":mode=="yes"?"yes\n":mode=="no"?"no\n":mode=="skip-version"?"skip-version\n":"play\n"));
    using var output=new StringWriter();Console.SetOut(output);using var cancel=new CancellationTokenSource();
    var watch=Stopwatch.StartNew();int code=new DesktopSetup(data,pack,new LinuxSetupDialogs(),cancel).Run("2.0",root);string text=output.ToString();
    if(mode=="fast"&&text.Length!=0)throw new Exception("Fast check revealed a window");
    if(mode=="skip"&&(!text.Contains("V\t5\t")||watch.ElapsedMilliseconds>2200))throw new Exception("Slow-check Skip failed");
    if(mode=="failure"&&!text.Contains("V\t6\t"))throw new Exception("Failure prompt missing");
    if((mode is "yes" or "no" or "skip-version")&&
       (!text.Contains("V\t7\t")||!text.Contains("v3.0")||!text.Contains("Fixture notes\u001eSecond line")))
        throw new Exception("Confirmation, version or changelog missing");
    if(GameUpdater.Skipped!=(mode=="skip-version"))throw new Exception("Only the explicit version skip should persist");
    if(GameUpdater.Applied!=(mode=="yes")||code!=(mode=="yes"?4:0))throw new Exception("Update decision/restart mismatch");
   }
  }
  finally{Directory.Delete(root,true);}
  Console.SetOut(new StreamWriter(Console.OpenStandardOutput()){AutoFlush=true});Console.WriteLine("PASS Linux update UI: invisible fast checks, delayed Skip, failure, changelog, version skip, No and Yes/restart; offline fixtures");
 }
}

sealed class BundleHandler(string mode):HttpMessageHandler {
 protected override Task<HttpResponseMessage> SendAsync(HttpRequestMessage request,CancellationToken token) {
  if(request.RequestUri!.AbsoluteUri!=LanguageBundle.DownloadUrl)throw new Exception("Wrong download URL");
  if(mode=="offline")throw new HttpRequestException("Offline");
  if(mode=="timeout")throw new TaskCanceledException("Timeout");
  return Task.FromResult(new HttpResponseMessage(HttpStatusCode.OK) {
   Content=mode=="success"?new StreamContent(File.OpenRead("Source/resources/Catherine-Languages.zip")):new ByteArrayContent(new byte[]{1,2,3})
  });
 }
}

namespace Catherine.AssetSetup
{
 sealed record ProgressState(string Stage,string Detail,double Fraction);
 sealed class LinuxSetupDialogs {public void Report(ProgressState p){} public string? PickFile(string title)=>null;public string? PickDirectory()=>"fixture";}
 sealed class GameUpdater:IDisposable
 {
  public static string ExpectedRoot="", Mode="";public static bool Applied,Skipped;readonly CancellationToken token;
  public string Version=>"v3.0";
  public string Notes=>"Fixture notes\nSecond line";
  public void SkipVersion(){Skipped=true;}
  public GameUpdater(string root,string exe,Action<ProgressState> report,CancellationToken token){
   if(root!=ExpectedRoot || exe!=Path.Combine(ExpectedRoot,"catherine"))throw new Exception("Updater targeted the data folder");
   this.token=token;
  }
  public bool Check(string version){if(Mode=="skip")Task.Delay(10000,token).GetAwaiter().GetResult();if(Mode=="failure")throw new IOException("Offline fixture");return Mode is "no" or "yes" or "skip-version";}
  public void DownloadAndApply(bool restart){Applied=true;}public void Dispose(){}
 }
 sealed class AssetManifest {public string Locale=>"western";public static AssetManifest Load(string p)=>new();}
 static class AssetProfiles {public static string Manifest(string locale)=>"fixture";public static string ManifestPath(string root,string pack)=>"fixture";}
 sealed class NupUpdateRequiredException:IOException {}
 sealed class ContainerSource:IDisposable {public bool Ready=>true;public bool SupportsUpdate=>true;public AssetManifest Profile=>new();public ContainerSource(string root,string keys){}public void ScanGame(string path,CancellationToken token){}public void ScanUpdate(string path,CancellationToken token){}public void Dispose(){}}
 sealed record SourceCandidate(string Folder,string Locale);
 sealed record SourceSearchResult(List<SourceCandidate> Candidates,List<string> Problems);
 static class SourceDiscovery {public static string Normalize(string p)=>p;public static List<string> FindRoots(string path,Action<ProgressState> report,CancellationToken token)=>new();public static SourceSearchResult CheckCandidates(string root,IReadOnlyList<string> paths,Action<ProgressState> report,CancellationToken token,bool verifyContents)=>new(new(){new SourceCandidate("folder","western")},new());}
 static class KeyFileNames {public static string Primary=>"fixture.keys";}
 sealed class Installer {public Installer(string root,string pack,bool headless,Action<ProgressState> report,Func<bool,string?> select,Action<string> log,CancellationToken token,bool packed,AssetManifest? profile){}public void EnsureShaders(){}public void RunContainer(ContainerSource c){}public void RunExtracted(string folder){}}
}
