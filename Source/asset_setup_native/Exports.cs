using System.Runtime.InteropServices;
using System.Text;
namespace Catherine.AssetSetup;

static unsafe class NativeExports
{
 sealed class Session : IDisposable
 {
  internal readonly string Root,Pack;
  internal readonly CancellationTokenSource Cancel=new();
  internal ContainerSource? Container;
  internal GameUpdater? Updater;
  internal SourceSearchResult? Search;
  internal string Error="";
  internal delegate* unmanaged<nint,char*,char*,double,void> Callback;
  internal nint User;
  internal Session(string root,string pack){Root=Path.GetFullPath(root);Pack=Path.GetFullPath(pack);}
  internal void Report(ProgressState state){if(Callback!=null)fixed(char* stage=state.Stage,detail=state.Detail)Callback(User,stage,detail,state.Fraction);}
  public void Dispose(){Updater?.Dispose();Container?.Dispose();Cancel.Dispose();}
 }
 static string Text(char* p)=>p==null?"":new string(p);
 static Session Get(nint handle)=>(Session)GCHandle.FromIntPtr(handle).Target!;
 [UnmanagedCallersOnly(EntryPoint="catherine_setup_create")]
 public static nint Create(char* root,char* pack,delegate* unmanaged<nint,char*,char*,double,void> callback,nint user)
 {
  try{var s=new Session(Text(root),Text(pack)){Callback=callback,User=user};return GCHandle.ToIntPtr(GCHandle.Alloc(s));}catch{return 0;}
 }
 [UnmanagedCallersOnly(EntryPoint="catherine_setup_destroy")]
 public static void Destroy(nint handle){if(handle==0)return;var g=GCHandle.FromIntPtr(handle);((Session)g.Target!).Dispose();g.Free();}
 [UnmanagedCallersOnly(EntryPoint="catherine_setup_cancel")]
 public static void Cancel(nint handle){if(handle!=0)Get(handle).Cancel.Cancel();}
 [UnmanagedCallersOnly(EntryPoint="catherine_setup_text")]
 public static nint ReadText(nint handle,int field,int index)
 {
  try{var s=Get(handle);string value=field switch{0=>s.Error,1=>s.Container?.Profile?.Locale??"",2=>KeyFileNames.Primary,3=>s.Search?.Candidates[index].Folder??"",4=>s.Search?.Candidates[index].ToString()??"",5=>s.Container==null?"":s.Container.Ready?"ready":"keys",6=>s.Updater?.Version??"",8=>LanguageBundle.Available(LanguageBundle.InstallRoot)?"yes":"",7=>s.Updater?.Notes.ReplaceLineEndings("\r\n")??"",_=>""};return Marshal.StringToCoTaskMemUni(value);}catch{return 0;}
 }
 [UnmanagedCallersOnly(EntryPoint="catherine_setup_operation")]
 public static int Operation(nint handle,int operation,char* argument)
 {
  var s=Get(handle);string path=Text(argument);s.Error="";
  try
  {
   var token=s.Cancel.Token;token.ThrowIfCancellationRequested();
   switch(operation)
   {
    case 1:
     s.Container?.Dispose();s.Container=null;s.Container=new ContainerSource(s.Root,path);break;
    case 2:
     (s.Container??=new ContainerSource(s.Root,"")).ScanGame(path,token);
     LanguageBundle.Prepare(LanguageBundle.InstallRoot,token);break;
    case 3:
     s.Container!.ScanUpdate(path,token);break;
    case 4:
     path=SourceDiscovery.Normalize(path);
     var folders=SourceDiscovery.FindRoots(path,s.Report,token);
     s.Search=SourceDiscovery.CheckCandidates(s.Root,folders.Count==0?new[]{path}:folders,s.Report,token,verifyContents:false);
     if(s.Search.Candidates.Count==0){s.Error=string.Join("\n\n",s.Search.Problems);if(s.Error.Length==0)s.Error="No complete extracted game set was found.";SaveReport(s);}
     if(s.Search.Candidates.Count>0)LanguageBundle.Prepare(LanguageBundle.InstallRoot,token);
     return s.Search.Candidates.Count;
    case 5:
     var chosen=s.Search?.Candidates.FirstOrDefault(c=>Path.GetFullPath(c.Folder).Equals(Path.GetFullPath(path),StringComparison.OrdinalIgnoreCase));
     var selected=chosen!=null&&chosen.Locale.Length!=0?AssetManifest.Load(Path.Combine(s.Root,AssetProfiles.Manifest(chosen.Locale))):AssetProfiles.DetectFolder(s.Root,path,token);
     if(selected==null)throw new IOException("Could not identify the extracted game version. Select one game set.");
     using(var gate=new FileStream(s.Pack+".setup-lock",FileMode.OpenOrCreate,FileAccess.ReadWrite,FileShare.None))
      new Installer(s.Root,s.Pack,true,s.Report,_=>null,_=>{},token,true,selected).RunExtracted(path);
     break;
    case 6:
     if(s.Container?.Ready!=true)throw new IOException("Select your keys and base game first.");
     using(var gate=new FileStream(s.Pack+".setup-lock",FileMode.OpenOrCreate,FileAccess.ReadWrite,FileShare.None))
      new Installer(s.Root,s.Pack,true,s.Report,_=>null,_=>{},token,true,s.Container.Profile).RunContainer(s.Container);
     break;
    case 7:
     PackageUpdate.Recover(s.Pack);
     var manifest=AssetManifest.Load(AssetProfiles.ManifestPath(s.Root,s.Pack));
     using(var gate=new FileStream(s.Pack+".setup-lock",FileMode.OpenOrCreate,FileAccess.ReadWrite,FileShare.None))
      new Installer(s.Root,s.Pack,true,s.Report,_=>null,_=>{},token,true,manifest).EnsureShaders();
     break;
    case 8:
     s.Updater=new GameUpdater(s.Root,Environment.ProcessPath!,s.Report,token);
     return s.Updater.Check(path,Environment.GetEnvironmentVariable("CATHERINE_UPDATER_TEST_RELEASE"))?1:0;
    case 10:
     using(var cleanup=new GameUpdater(s.Root,Environment.ProcessPath!,s.Report,token))cleanup.Cleanup();break;
    case 12:
     LanguageBundle.Apply(LanguageBundle.InstallRoot,s.Root,int.Parse(path),token);break;
    case 11:
     if(s.Updater==null)throw new IOException("Check for updates first.");
     s.Updater.SkipVersion();break;
    case 9:
     if(s.Updater==null)throw new IOException("Check for updates first.");
     s.Updater.DownloadAndApply();break;
    default:throw new ArgumentException("Unknown setup operation.");
   }
   return 0;
  }
  catch(OperationCanceledException)when(operation==8&&!s.Cancel.IsCancellationRequested)
  {
   s.Error="The update check timed out. GitHub could not be reached.";
   SaveReport(s);return -1;
  }
  catch(OperationCanceledException){return -2;}
  catch(Exception error)
  {
   if(operation==3)
   {
    // ScanUpdate discards a rejected update; retain the validated base game and keys.
    s.Error=error is NupUpdateRequiredException?error.Message:"This is the wrong update, if you click install now it will be ignored.";
   }
   else if(operation is 1 or 2)
   {
    if(error is LibHac.Common.Keys.MissingKeyException or InvalidDataException || error is not IOException && error is not UnauthorizedAccessException)
    {s.Container?.Dispose();s.Container=null;s.Error="The supplied keys could not decrypt this file, or the container is damaged. Select your keys again and check the game dump.";}
    else s.Error=error.Message;
   }
   else s.Error=error.GetBaseException().Message;
   SaveReport(s);return -1;
  }
 }
 static void SaveReport(Session s){try{File.WriteAllText(Path.Combine(s.Root,"assets-setup-report.txt"),s.Error);}catch(IOException){}catch(UnauthorizedAccessException){}}
 [UnmanagedCallersOnly(EntryPoint="catherine_setup_translate")]
 public static int Translate(byte* code,int size,byte* control,nint* binary,int* length,nint* resources)
 {
  try{var result=Shaders.Translate(new ReadOnlySpan<byte>(code,size).ToArray(),new ReadOnlySpan<byte>(control,0x800).ToArray());*binary=Marshal.AllocCoTaskMem(result.binary.Length);Marshal.Copy(result.binary,0,*binary,result.binary.Length);*length=result.binary.Length;*resources=Marshal.StringToCoTaskMemUTF8(result.resources);return 1;}catch{return 0;}
 }
 [UnmanagedCallersOnly(EntryPoint="catherine_setup_native_probe")]
 public static int Probe(byte* root){try{var manifest=AssetManifest.Load(Path.Combine(Marshal.PtrToStringUTF8((nint)root)!,"assets-required.json"));return manifest.Files.Count;}catch(Exception e){Console.Error.WriteLine(e);return -1;}}
}
