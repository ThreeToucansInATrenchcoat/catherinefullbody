namespace Catherine.AssetSetup;

record ProgressState(string Stage,string Detail,double Fraction);

static class UpdaterTests {
 const string ExistingPack="preserve Russian.pak",BundledTranslation="bundled translation";
 static readonly string ExeName=OperatingSystem.IsWindows()?"Catherine.exe":"catherine";
 static void Assert(bool value,string message){if(!value)throw new Exception(message);}

 sealed class Fixture {
  internal readonly string Root,Exe,Work,Stage;
  internal Fixture(string parent,string name,bool russian=true){
   Root=Path.Combine(parent,name);Directory.CreateDirectory(Root);
   Exe=Path.Combine(Root,ExeName);File.WriteAllText(Exe,"old executable");
   foreach(string file in new[]{"assets.pak","catherine-settings.ini","save.dat"})
    File.WriteAllText(Path.Combine(Root,file),"preserve "+file);
   if(russian)File.WriteAllText(Path.Combine(Root,"Russian.pak"),ExistingPack);
   Work=Path.Combine(Root,".catherine-update-fixture");Stage=Path.Combine(Work,"new");
   Directory.CreateDirectory(Stage);
  }
  internal string Pack=>Path.Combine(Root,"Russian.pak");
  internal void StageRelease(bool russian=true){
   File.WriteAllText(Path.Combine(Stage,ExeName),"new executable");
   File.WriteAllText(Path.Combine(Stage,"version.txt"),"1.3.4");
   if(russian)File.WriteAllText(Path.Combine(Stage,"Russian.pak"),BundledTranslation);
  }
  internal void Preserved(bool russian=true){
   foreach(string file in new[]{"assets.pak","catherine-settings.ini","save.dat"})
    Assert(File.ReadAllText(Path.Combine(Root,file))=="preserve "+file,"modified user data: "+file);
   if(russian)Assert(File.ReadAllText(Pack)==ExistingPack,"modified existing translation");
  }
 }

 static void BundledPack(string parent,bool existing){
  var f=new Fixture(parent,existing?"bundled-existing":"bundled-missing",existing);f.StageRelease();
  DateTime originalTime=existing?File.GetLastWriteTimeUtc(f.Pack):default;
  using(var update=new GameUpdater(f.Root,f.Exe,_=>{},CancellationToken.None))
   update.ApplyStaged(f.Stage,new[]{ExeName,"Russian.pak","version.txt"},f.Work,false);
  Assert(File.ReadAllText(f.Exe)=="new executable","bundled update executable");
  Assert(File.ReadAllText(Path.Combine(f.Root,"version.txt"))=="1.3.4","bundled update version");
  Assert(File.Exists(f.Pack)==existing,"legacy pack installation changed");
  string journal=File.ReadAllText(Path.Combine(f.Work,"journal"));
  if(existing){
   Assert(!journal.Contains("Russian.pak"),"existing translation was journaled or replaced");
   Assert(File.GetLastWriteTimeUtc(f.Pack)==originalTime,"existing translation was rewritten");
   Assert(File.ReadAllText(Path.Combine(f.Stage,"Russian.pak"))==BundledTranslation,"unused bundled translation not retained in stage");
  }else Assert(!journal.Contains("Russian.pak"),"legacy pack journaled");
  f.Preserved(existing);GameUpdater.Recover(f.Root,f.Exe);
  Assert(!Directory.Exists(f.Work)&&File.Exists(f.Pack)==existing,"successful update cleanup removed translation");
 }

 static void CancelBundled(string parent,bool existing){
  var f=new Fixture(parent,existing?"cancel-existing":"cancel-missing",existing);f.StageRelease();
  using var cancel=new CancellationTokenSource();
  string cancelAfter=ExeName;
  using(var update=new GameUpdater(f.Root,f.Exe,p=>{if(p.Stage=="Applying update"&&p.Detail==cancelAfter)cancel.Cancel();},cancel.Token)){
   try{
    update.ApplyStaged(f.Stage,existing?new[]{ExeName,"Russian.pak","version.txt"}:new[]{"Russian.pak",ExeName,"version.txt"},f.Work,false);
    throw new Exception("cancellation not raised");
   }catch(OperationCanceledException){}
  }
  Assert(File.ReadAllText(f.Exe)=="old executable"&&!File.Exists(Path.Combine(f.Root,"version.txt")),"cancel rollback");
  Assert(existing?File.ReadAllText(f.Pack)==ExistingPack:!File.Exists(f.Pack),"translation cancellation rollback");
  Assert(!File.Exists(Path.Combine(f.Work,"journal")),"cancel retained journal");f.Preserved(existing);
 }

 static void Recovery(string parent,bool existing){
  var f=new Fixture(parent,existing?"recover-existing":"recover-missing",existing);
  Directory.CreateDirectory(Path.Combine(f.Work,"old"));
  File.Move(f.Exe,Path.Combine(f.Work,"old","0"));File.WriteAllText(f.Exe,"interrupted executable");
  string journal="0|1|"+ExeName+"\n";
  if(!existing){File.WriteAllText(f.Pack,BundledTranslation);journal+="1|0|Russian.pak\n";}
  File.WriteAllText(Path.Combine(f.Work,"journal"),journal);GameUpdater.Recover(f.Root,f.Exe);
  Assert(File.ReadAllText(f.Exe)=="old executable"&&!Directory.Exists(f.Work),"interruption recovery");
  Assert(File.ReadAllText(f.Pack)==(existing?ExistingPack:BundledTranslation),"translation interruption recovery");f.Preserved(existing);
 }

 static bool ExistingLink(string parent){
  var f=new Fixture(parent,"existing-link",false);f.StageRelease();
  string outside=Path.Combine(parent,"link-target.pak");File.WriteAllText(outside,"outside translation");
  try{File.CreateSymbolicLink(f.Pack,outside);}
  catch(UnauthorizedAccessException){Console.WriteLine("SKIP: existing-pack symbolic link creation is not permitted on this host.");return false;}
  catch(PlatformNotSupportedException){Console.WriteLine("SKIP: symbolic links are not supported on this host.");return false;}
  catch(IOException e) when((e.HResult&0xffff)==1314){Console.WriteLine("SKIP: symbolic link privilege is unavailable on this host.");return false;}
  using(var update=new GameUpdater(f.Root,f.Exe,_=>{},CancellationToken.None)){
   try{update.ApplyStaged(f.Stage,new[]{"Russian.pak",ExeName,"version.txt"},f.Work,false);throw new Exception("existing language link was accepted");}
   catch(IOException){}
  }
  Assert((File.GetAttributes(f.Pack)&FileAttributes.ReparsePoint)!=0,"existing language link was changed");
  Assert(File.ReadAllText(outside)=="outside translation"&&File.ReadAllText(f.Exe)=="old executable","update wrote through language link");
  Assert(!File.Exists(Path.Combine(f.Work,"journal")),"language link was journaled");f.Preserved(false);return true;
 }

 static int Main(string[] args){
  string root=Path.GetFullPath(args[0]);Directory.CreateDirectory(root);
  string ini=Path.Combine(root,"catherine-settings.ini");
  File.WriteAllText(ini,"[Catherine]\r\nFps=73\r\n");
  Assert(GameUpdater.SkippedVersion(ini)=="","unexpected skip");
  GameUpdater.SkippedVersion(ini,"v2.0.1");
  Assert(GameUpdater.SkippedVersion(ini)=="v2.0.1","lost skip");
  GameUpdater.SkippedVersion(ini,"v2.0.2");
  Assert(File.ReadAllText(ini)=="[Catherine]\r\nFps=73\r\n[Updater]\r\nSkippedVersion=v2.0.2\r\n","INI not preserved");
  Assert(GameUpdater.FormatNotes("## Changes\r\n- **Fixed** [setup](https://example.org)\n<img src=\"art\">")=="Changes\n\u2022 Fixed setup","Markdown cleanup");
  Assert(GameUpdater.FormatNotes(null).Length>0&&GameUpdater.FormatNotes(new string('a',20000)).Length<11000,"notes bounds");
  Assert(!GameUpdater.Newer("v1.2.2","1.2.2")&&!GameUpdater.Newer("v1.2","1.2.0"),"equal versions");
  Assert(GameUpdater.Newer("v1.2.3","1.2.2")&&!GameUpdater.Newer("v1.2.2","1.3.0"),"upgrade only");
  Assert(!GameUpdater.Newer("v1.4-beta","1.2.2")&&!GameUpdater.Newer("v1.4","1.3-beta"),"stable only");
  Assert(!GameUpdater.RuntimeFile("Catherine-Languages.zip"),"setup-only language archive accepted as runtime");
  Assert(GameUpdater.RuntimeFile("Russian.pak"),"bundled translation rejected");
  string[] unsafeNames={"../Catherine.exe","/Catherine.exe","CathAssets/../save.dat","assets.pak","save.dat","catherine-settings.ini",
   "../Russian.pak","./Russian.pak","/Russian.pak","C:/Russian.pak","..\\Russian.pak","Russian.pak/child.txt","CathAssets/Russian.pak",
   "russian.pak","RUSSIAN.PAK","Russian.pak.","Russian.pak ","Russian.pak:stream","Russian.pak/../save.dat"};
  foreach(string name in unsafeNames)Assert(!GameUpdater.RuntimeFile(name),"unsafe path accepted: "+name);
  var bad=new Fixture(root,"unsafe-paths");bad.StageRelease();
  foreach(string name in unsafeNames){
   using var update=new GameUpdater(bad.Root,bad.Exe,_=>{},CancellationToken.None);
   try{update.ApplyStaged(bad.Stage,new[]{name},bad.Work,false);throw new Exception("unsafe installation accepted: "+name);}catch(IOException){}
   Assert(File.ReadAllText(bad.Exe)=="old executable","unsafe path changed executable");bad.Preserved();
  }
  var extra=new Fixture(root,"new-runtime-file");extra.StageRelease(false);
  File.WriteAllText(Path.Combine(extra.Stage,"new-runtime.dat"),"future release file");
  using(var update=new GameUpdater(extra.Root,extra.Exe,_=>{},CancellationToken.None))
   update.ApplyStaged(extra.Stage,new[]{ExeName,"version.txt","new-runtime.dat","Catherine-Languages.zip"},extra.Work,false);
  Assert(File.ReadAllText(Path.Combine(extra.Root,"new-runtime.dat"))=="future release file","new runtime file rejected");
  Assert(!File.Exists(Path.Combine(extra.Root,"Catherine-Languages.zip")),"setup archive installed by updater");
  extra.Preserved();
  BundledPack(root,false);BundledPack(root,true);CancelBundled(root,false);CancelBundled(root,true);
  Recovery(root,false);Recovery(root,true);bool linkTested=ExistingLink(root);
  var legacy=new Fixture(root,"package-without-translation");legacy.StageRelease(false);
  using(var update=new GameUpdater(legacy.Root,legacy.Exe,_=>{},CancellationToken.None))
   update.ApplyStaged(legacy.Stage,new[]{ExeName,"version.txt"},legacy.Work,false);
  legacy.Preserved();

  // Explicit opt-in only. Default checks do not contact GitHub or launch a game.
  if(args.Skip(1).Contains("--download-v1.2.2")){
   var download=new Fixture(root,"",true);
   using var update=new GameUpdater(download.Root,download.Exe,p=>Console.WriteLine($"{p.Fraction:F3} {p.Stage}: {p.Detail}"),CancellationToken.None);
   Assert(!update.Check("999.0.0"),"offered a downgrade on normal launch");
   Assert(update.Check("1.3.4","v1.2.2"),"explicit downgrade test missing");update.DownloadAndApply(false);
   Assert(File.ReadAllText(Path.Combine(root,"version.txt")).Trim()=="1.2.2","downloaded version");
   Assert(new FileInfo(download.Exe).Length>1024*1024,"real executable not installed");download.Preserved();
  }
  File.WriteAllText(Path.Combine(root,"result.json"),System.Text.Json.JsonSerializer.Serialize(new{
   passed=true,bundled_missing=true,bundled_existing_preserved=true,cancel_missing=true,cancel_existing=true,
   recovery_missing=true,recovery_existing=true,legacy_package_preserved=true,unsafe_names=unsafeNames.Length,
   symbolic_link_tested=linkTested,download_requested=args.Skip(1).Contains("--download-v1.2.2")
  }));
  Console.WriteLine("PASS: new runtime files, setup-only archive skip, missing/existing installation, cancellation and recovery, safe paths and optional-language preservation.");return 0;
 }
}
