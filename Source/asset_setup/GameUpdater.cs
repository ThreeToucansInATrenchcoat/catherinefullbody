using System.Diagnostics;
using System.IO.Compression;
using System.Formats.Tar;
using System.Net.Http;
using System.Security.Cryptography;
using System.Text.Json;
using System.Text.RegularExpressions;

namespace Catherine.AssetSetup;

// Stable releases only. A test tag must be explicitly selected by the caller;
// normal launches never downgrade or cross from Beta to stable automatically.
sealed class GameUpdater : IDisposable
{
 internal const string Repository="ThreeToucansInATrenchcoat/catherinefullbody";
 internal string Version {get;private set;}="";
 internal string Notes {get;private set;}="";
 internal string DownloadUrl="",Digest="";internal long DownloadBytes;
 readonly string root,currentExe;readonly Action<ProgressState> report;
 readonly CancellationToken cancel;
 FileStream? gate;
 public void Dispose()=>gate?.Dispose();
 static readonly HttpClient http=CreateClient();
 static HttpClient CreateClient(){var c=new HttpClient{Timeout=TimeSpan.FromMinutes(15)};c.DefaultRequestHeaders.UserAgent.ParseAdd("Catherine-PC-Updater/1.0");return c;}
 internal GameUpdater(string root,string exe,Action<ProgressState> report,CancellationToken token)
 {this.root=Path.GetFullPath(root);currentExe=Path.GetFullPath(exe);this.report=report;cancel=token;}
 internal static bool Newer(string candidate,string current){
  static System.Version? Parse(string s)=>Regex.IsMatch(s,@"^v?\d+(\.\d+){1,3}$")&&System.Version.TryParse(s.TrimStart('v'),out var v)?v:null;
  var a=Parse(candidate);var b=Parse(current);
  static System.Version Normalize(System.Version v)=>new(v.Major,v.Minor,Math.Max(0,v.Build),Math.Max(0,v.Revision));
  return a!=null&&b!=null&&Normalize(a)>Normalize(b);
 }
 // Render GitHub notes as text only, without opening links or fetching images.
 internal static string FormatNotes(string? body){
  if(string.IsNullOrWhiteSpace(body))return "No release notes were provided.";
  // Keep the UTF-8 desktop message within the Linux reader's 32 KiB line buffer.
  bool truncated=body.Length>10000;
  if(truncated)body=body[..(char.IsHighSurrogate(body[9999])?9999:10000)];
  var lines=new List<string>();
  foreach(string raw in body.ReplaceLineEndings("\n").Split('\n')){
   string line=Regex.Replace(raw,@"[\x00-\x1F]"," ").Trim();
   if(line.StartsWith("<img",StringComparison.OrdinalIgnoreCase)||line.StartsWith("![")||line is "---" or "***")continue;
   line=Regex.Replace(line,@"^#{1,6}\s+","").Replace("**","").Replace("`","");
   line=Regex.Replace(line,@"\[([^\[\]]+)\]\([^)]*\)","$1");
   if(line.StartsWith("- ")||line.StartsWith("* "))line="\u2022 "+line[2..];
   else if(line.Length>1&&line.StartsWith('*')&&line.EndsWith('*'))line=line[1..^1];
   if(line.Length>0||lines.Count>0&&lines[^1].Length>0)lines.Add(line);
  }
  if(truncated)lines.Add("... Full release notes are on GitHub.");
  string result=string.Join('\n',lines).Trim();
  return result.Length==0?"No release notes were provided.":result;
 }
 string SettingsPath => Path.Combine(Environment.GetEnvironmentVariable("RECOMPLAUNCHER_DATA") is {Length:>0} data?data:root,"catherine-settings.ini");
 internal static string SkippedVersion(string path,string? save=null){
  string text="";
  System.Text.Encoding encoding=new System.Text.UTF8Encoding(false,true);
  if(File.Exists(path)){
   using var reader=new StreamReader(path,encoding,true);
   text=reader.ReadToEnd();
   encoding=reader.CurrentEncoding;
  }
  string newline=text.Contains("\r\n")?"\r\n":"\n";
  var lines=text.ReplaceLineEndings("\n").Split('\n').ToList();
  int section=-1,key=-1;bool active=false;
  for(int i=0;i<lines.Count;i++){
   string line=lines[i].Trim();
   if(line.StartsWith('[')){
    active=line.Equals("[Updater]",StringComparison.OrdinalIgnoreCase);
    if(active)section=i;
   }else if(active){
    int eq=line.IndexOf('=');
    if(eq>0&&line[..eq].Trim().Equals("SkippedVersion",StringComparison.OrdinalIgnoreCase))key=i;
   }
  }
  if(save==null)return key<0?"":lines[key].Split('=',2)[1].Trim();
  if(!Regex.IsMatch(save,@"^v?\d+(\.\d+){1,3}\z"))throw new ArgumentException("Invalid release tag.");
  string entry="SkippedVersion="+save;
  if(key>=0)lines[key]=entry;
  else if(section>=0)lines.Insert(section+1,entry);
  else {if(lines[^1].Length==0)lines.RemoveAt(lines.Count-1);lines.Add("[Updater]");lines.Add(entry);lines.Add("");}
  string tmp=path+"."+Guid.NewGuid().ToString("N")+".tmp";
  try{
   File.WriteAllText(tmp,string.Join(newline,lines),encoding);
   File.Move(tmp,path,true);
  }finally{File.Delete(tmp);}
  return save;
 }
 internal void SkipVersion()=>SkippedVersion(SettingsPath,Version);
 internal void Cleanup(){gate ??= new FileStream(Path.Combine(root,".catherine-update.lock"),FileMode.OpenOrCreate,FileAccess.ReadWrite,FileShare.None,1,FileOptions.DeleteOnClose);Recover(root,currentExe);}
 internal bool Check(string current,string? testTag=null){
  gate ??= new FileStream(Path.Combine(root,".catherine-update.lock"),FileMode.OpenOrCreate,FileAccess.ReadWrite,FileShare.None,1,FileOptions.DeleteOnClose);
  Recover(root,currentExe);
  // Developer/Beta labels deliberately do not match stable semantic versions.
  if(testTag==null&&!Regex.IsMatch(current,@"^\d+(\.\d+){1,3}$"))return false;
  string endpoint=testTag==null?"latest":"tags/"+Uri.EscapeDataString(testTag);
  using var timeout=CancellationTokenSource.CreateLinkedTokenSource(cancel);timeout.CancelAfter(TimeSpan.FromSeconds(5));
  var bytes=http.GetByteArrayAsync("https://api.github.com/repos/"+Repository+"/releases/"+endpoint,timeout.Token).GetAwaiter().GetResult();
  if(bytes.Length>2*1024*1024)throw new IOException("Release metadata is too large.");
  using var doc=JsonDocument.Parse(bytes);var r=doc.RootElement;
  if(r.GetProperty("draft").GetBoolean()||r.GetProperty("prerelease").GetBoolean())return false;
  Version=r.GetProperty("tag_name").GetString()??"";
  if(!Regex.IsMatch(Version,@"^v?\d+(\.\d+){1,3}$")||(testTag==null&&!Newer(Version,current)))return false;
  if(testTag==null&&SkippedVersion(SettingsPath).TrimStart('v')==Version.TrimStart('v'))return false;
  Notes=FormatNotes(r.TryGetProperty("body",out var body)&&body.ValueKind==JsonValueKind.String?body.GetString():null);
  string platform=OperatingSystem.IsWindows()?"Windows-x86_64.zip":"Linux-x86_64.tar.gz";
  var matches=r.GetProperty("assets").EnumerateArray().Where(a=>(a.GetProperty("name").GetString()??"").EndsWith("-"+platform,StringComparison.Ordinal)).ToArray();
  if(matches.Length!=1)throw new IOException("No unique update package is available for this platform.");
  var asset=matches[0];DownloadUrl=asset.GetProperty("browser_download_url").GetString()??"";
  if(!DownloadUrl.StartsWith("https://github.com/"+Repository+"/releases/download/",StringComparison.Ordinal))throw new IOException("Invalid update download location.");
  DownloadBytes=asset.GetProperty("size").GetInt64();
  Digest=asset.TryGetProperty("digest",out var digest)?digest.GetString()??"":"";
  if(DownloadBytes<=0||DownloadBytes>1024L*1024*1024||!Regex.IsMatch(Digest,"^sha256:[0-9a-fA-F]{64}$"))throw new IOException("The release has no supported verification digest.");
  return true;
 }
 internal static bool RuntimeFile(string name){
  // GitHub release contents may add runtime files without a client update.
  // Paths must remain inside the installation and must never replace user data.
  if(string.IsNullOrEmpty(name)||name.Contains('\\')||name.Contains(':')||name.StartsWith('/'))return false;
  var parts=name.Split('/');
  if(parts.Any(p=>p is "" or "." or ".." || p.EndsWith('.') || p.EndsWith(' ') || p.Any(c=>c<32)))return false;
  string leaf=parts[^1];
  if(leaf.Equals("Catherine-Languages.zip",StringComparison.OrdinalIgnoreCase) ||
     leaf.Equals("assets.pak",StringComparison.OrdinalIgnoreCase) ||
     leaf.Equals("save.dat",StringComparison.OrdinalIgnoreCase) ||
     leaf.Equals("catherine-settings.ini",StringComparison.OrdinalIgnoreCase))return false;
  if(parts.Any(p=>p.Equals("recompdata",StringComparison.OrdinalIgnoreCase)||p.Equals("LanguagePacks",StringComparison.OrdinalIgnoreCase)))return false;
  if(parts.Any(p=>p.Equals("Russian.pak",StringComparison.OrdinalIgnoreCase)))return name=="Russian.pak";
  return true;
 }
 internal void DownloadAndApply(bool restart=true){
  string work=Path.Combine(root,".catherine-update-"+Guid.NewGuid().ToString("N"));Directory.CreateDirectory(work);
  try{
   string archive=Path.Combine(work,"release.download");
   report(new("Downloading update",Version,0));
   using(var response=http.GetAsync(DownloadUrl,HttpCompletionOption.ResponseHeadersRead,cancel).GetAwaiter().GetResult()){
    response.EnsureSuccessStatusCode();
    using var input=response.Content.ReadAsStream(cancel);using var output=File.Create(archive);
    byte[] buffer=new byte[128*1024];long total=0;int n;
    while((n=input.ReadAsync(buffer,cancel).AsTask().GetAwaiter().GetResult())!=0){
     total+=n;if(total>DownloadBytes)throw new IOException("The update exceeds its declared size.");output.Write(buffer,0,n);
     report(new("Downloading update",$"{Version} — {total/1048576.0:F1} / {DownloadBytes/1048576.0:F1} MB",.8*total/DownloadBytes));
    }
    if(total!=DownloadBytes)throw new IOException("The update download is incomplete.");
   }
   using(var stream=File.OpenRead(archive))if(!Convert.ToHexString(SHA256.HashData(stream)).Equals(Digest[7..],StringComparison.OrdinalIgnoreCase))throw new IOException("The update checksum does not match. Your installed game has not been changed.");
   cancel.ThrowIfCancellationRequested();report(new("Checking update",Version,.82));
   string stage=Path.Combine(work,"new");Directory.CreateDirectory(stage);var files=new List<string>();
   if(OperatingSystem.IsWindows()){
    using var zip=ZipFile.OpenRead(archive);long total=0;var unique=new HashSet<string>(StringComparer.OrdinalIgnoreCase);
    foreach(var entry in zip.Entries){
     cancel.ThrowIfCancellationRequested();string name=entry.FullName;
     if(name.EndsWith('/') || name=="Catherine-Languages.zip")continue;
     if(!RuntimeFile(name)||!unique.Add(name)||(entry.ExternalAttributes>>16&0xf000)==0xa000)throw new IOException("The update contains an unexpected file: "+name);
     total+=entry.Length;if(total>1024L*1024*1024||entry.Length>512L*1024*1024)throw new IOException("The update is oversized.");
     string target=Path.Combine(stage,name.Replace('/',Path.DirectorySeparatorChar));Directory.CreateDirectory(Path.GetDirectoryName(target)!);
     entry.ExtractToFile(target);files.Add(name);
    }
   }else{
    using var input=File.OpenRead(archive);using var gzip=new GZipStream(input,CompressionMode.Decompress);using var tar=new TarReader(gzip);
    long total=0;var unique=new HashSet<string>(StringComparer.Ordinal);TarEntry? entry;
    while((entry=tar.GetNextEntry())!=null){
     cancel.ThrowIfCancellationRequested();string name=entry.Name;
     if(entry.EntryType==TarEntryType.Directory || name=="Catherine-Languages.zip")continue;
     if(entry.EntryType is not(TarEntryType.RegularFile or TarEntryType.V7RegularFile)||!RuntimeFile(name)||!unique.Add(name))throw new IOException("The update contains an unexpected file: "+name);
     total+=entry.Length;if(total>1024L*1024*1024||entry.Length>512L*1024*1024)throw new IOException("The update is oversized.");
     string target=Path.Combine(stage,name);Directory.CreateDirectory(Path.GetDirectoryName(target)!);
     using(var output=File.Create(target))entry.DataStream?.CopyTo(output);
     File.SetUnixFileMode(target,name=="catherine"?UnixFileMode.UserRead|UnixFileMode.UserWrite|UnixFileMode.UserExecute|UnixFileMode.GroupRead|UnixFileMode.GroupExecute|UnixFileMode.OtherRead|UnixFileMode.OtherExecute:UnixFileMode.UserRead|UnixFileMode.UserWrite|UnixFileMode.GroupRead|UnixFileMode.OtherRead);
     files.Add(name);
    }
   }
   if(!files.Contains(OperatingSystem.IsWindows()?"Catherine.exe":"catherine")||!files.Contains("version.txt"))throw new IOException("The update is missing the game executable or version.");
   if(File.ReadAllText(Path.Combine(stage,"version.txt")).Trim()!=Version.TrimStart('v'))throw new IOException("The packaged version does not match the release.");
   // Download and validate everything before touching the installed runtime.
   // A loaded Windows EXE can be renamed, so no updater helper EXE is needed.
   ApplyStaged(stage,files,work,restart);
  }finally{if(!File.Exists(Path.Combine(work,"journal"))||File.Exists(Path.Combine(work,"applied")))try{Directory.Delete(work,true);}catch(IOException){}catch(UnauthorizedAccessException){}}
 }
 internal void ApplyStaged(string stage,IReadOnlyList<string> files,string work,bool restart){
  var committed=new List<(string Target,string? Backup)>();string backup=Path.Combine(work,"old");Directory.CreateDirectory(backup);
  try{
   for(int i=0;i<files.Count;++i){
    cancel.ThrowIfCancellationRequested();string name=files[i];
    if(name=="Catherine-Languages.zip")continue;
    if(!RuntimeFile(name))throw new IOException("Unsafe runtime update path.");
    string target=name==(OperatingSystem.IsWindows()?"Catherine.exe":"catherine")?currentExe:Path.Combine(root,name.Replace('/',Path.DirectorySeparatorChar));
    if(!Path.GetDirectoryName(currentExe)!.Equals(root,StringComparison.OrdinalIgnoreCase))throw new IOException("The game executable is outside the update directory.");
    // Reject links in every parent component; never write through user-created links.
    for(string? at=target;at!=null&&at.Length>=root.Length;at=Path.GetDirectoryName(at))
     if((File.Exists(at)||Directory.Exists(at))&&(File.GetAttributes(at)&FileAttributes.ReparsePoint)!=0)throw new IOException("Cannot update through a symbolic link: "+name);
    // Legacy Russian.pak is entirely user-managed, even for older releases.
    if(name=="Russian.pak")continue;
    Directory.CreateDirectory(Path.GetDirectoryName(target)!);
    string? old=null;
    File.AppendAllText(Path.Combine(work,"journal"),i+"|"+(File.Exists(target)?"1":"0")+"|"+(name==(OperatingSystem.IsWindows()?"Catherine.exe":"catherine")?Path.GetFileName(currentExe):name)+"\n");
    if(File.Exists(target)){old=Path.Combine(backup,i.ToString());File.Move(target,old);}
    committed.Add((target,old));File.Move(Path.Combine(stage,name.Replace('/',Path.DirectorySeparatorChar)),target);
    report(new("Applying update",name,.85+.14*(i+1)/files.Count));
   }
   cancel.ThrowIfCancellationRequested();
   File.WriteAllText(Path.Combine(work,"applied"),Version);
   if(restart){
    var start=new ProcessStartInfo(currentExe){UseShellExecute=false,WorkingDirectory=Environment.CurrentDirectory};
    foreach(var arg in Environment.GetCommandLineArgs().Skip(1))start.ArgumentList.Add(arg);
    start.Environment["CATHERINE_UPDATE_RESTARTED"]="1";
    start.Environment["CATHERINE_UPDATE_PARENT_PID"]=Environment.ProcessId.ToString();
    if(Process.Start(start)==null)throw new IOException("The updated game could not be restarted.");
   }
   report(new("Update installed",Version,1));
   // The previous executable may remain locked until this process exits. Keep
   // its backup for next-launch cleanup rather than treating that as failure.
  }catch{
   File.Delete(Path.Combine(work,"applied"));
   foreach(var item in committed.AsEnumerable().Reverse()){
    if(File.Exists(item.Target))File.Delete(item.Target);
    if(item.Backup!=null)File.Move(item.Backup,item.Target);
   }
   File.Delete(Path.Combine(work,"journal"));
   throw;
  }
 }
 internal static void Recover(string root,string exe){
  foreach(string work in Directory.EnumerateDirectories(root,".catherine-update-*")){
   if((File.GetAttributes(work)&FileAttributes.ReparsePoint)!=0)continue;
   string journal=Path.Combine(work,"journal");
   if(File.Exists(journal)&&!File.Exists(Path.Combine(work,"applied"))){
    foreach(string line in File.ReadAllLines(journal).Reverse()){
     var fields=line.Split('|');
     if(fields.Length!=3||!int.TryParse(fields[0],out int id)||id<0||fields[1] is not("0" or "1"))throw new IOException("Invalid update recovery journal.");
     string name=fields[2];
     if(!RuntimeFile(name)&&name!=Path.GetFileName(exe))throw new IOException("Unsafe update recovery path.");
     string target=Path.Combine(root,name.Replace('/',Path.DirectorySeparatorChar));
     for(string? at=target;at!=null&&at.Length>=root.Length;at=Path.GetDirectoryName(at))
      if((File.Exists(at)||Directory.Exists(at))&&(File.GetAttributes(at)&FileAttributes.ReparsePoint)!=0)throw new IOException("Unsafe update recovery link.");
     if(name=="Russian.pak")continue; // Old journals cannot remove a user-supplied pack.
     string old=Path.Combine(work,"old",id.ToString());
     if(File.Exists(old)){File.Delete(target);File.Move(old,target);}
     else if(fields[1]=="0")File.Delete(target);
    }
   }
   try{Directory.Delete(work,true);}catch(IOException){}catch(UnauthorizedAccessException){}
  }
 }
}
