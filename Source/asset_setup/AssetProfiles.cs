using System.IO.Compression;
using System.Security.Cryptography;
using System.Text;
using System.Text.Json;

namespace Catherine.AssetSetup;

static class AssetProfiles {
 public const long JapaneseRomfsSize=12277427360;
 public const long AsianRomfsSize=12973168572;
 public static string Id(string locale)=>locale is "ru" or "russian"?"russian":locale=="ja"?"japanese":locale=="asian"?"asian":"western";
 public static string Folder(string locale)=>locale is "ru" or "russian"?"Russian":locale=="ja"?"Japanese":locale=="asian"?"Asian":"Western";
 public static string Manifest(string locale)=>locale is "ru" or "russian"?"assets-required-russian.json":locale=="ja"?"assets-required-jpn.json":locale=="asian"?"assets-required-asian.json":"assets-required.json";
 public static string Package(string locale)=>locale is "ru" or "russian"?"assets-russian.pak":locale=="ja"?"assets-jpn.pak":locale=="asian"?"assets-asian.pak":"assets.pak";
 public static readonly string[] Manifests={"assets-required.json","assets-required-jpn.json","assets-required-asian.json","assets-required-russian.json"};
 static readonly Dictionary<string,(long Bytes,long Stamp,string Manifest)> known=new(OperatingSystem.IsWindows()?StringComparer.OrdinalIgnoreCase:StringComparer.Ordinal);
 sealed class Catalog {public List<Profile> Profiles {get;set;}=new();}
 sealed class Profile {
  public string Id {get;set;}="";public string Manifest {get;set;}="";
  public List<long> PackageBytes {get;set;}=new();public long RomfsBytes {get;set;}
  public string RomfsProbeEntry {get;set;}="";public string RomfsProbeSha256 {get;set;}="";
  public List<SourceProbe> SourceProbes {get;set;}=new();
 }
 sealed class SourceProbe {public string Name {get;set;}="";public long Bytes {get;set;}public int PrefixBytes {get;set;}public string Sha256 {get;set;}="";}
 static List<Profile> Profiles(string root){
  string path=Path.Combine(root,"assets-profiles.json");if(!File.Exists(path))return new();
  if(new FileInfo(path).Length>65536)throw new InvalidDataException("Asset profile list is too large.");
  var result=JsonSerializer.Deserialize<Catalog>(File.ReadAllText(path),new JsonSerializerOptions{PropertyNameCaseInsensitive=true})??throw new InvalidDataException("Asset profile list is empty.");
  foreach(var p in result.Profiles){
   if(p.Id is not("western" or "japanese" or "asian" or "russian")||p.Manifest!=Manifest(p.Id=="japanese"?"ja":p.Id)||p.RomfsBytes<=0||p.RomfsProbeEntry!="romfs/blocks/000000.bin"||!AssetManifest.IsHash(p.RomfsProbeSha256)||p.PackageBytes.Any(n=>n<=0))throw new InvalidDataException("Invalid asset profile record.");
   foreach(var probe in p.SourceProbes)if(probe.Name!="Base.cpk"||probe.Bytes<=0||probe.PrefixBytes<64||probe.PrefixBytes>1048576||!AssetManifest.IsHash(probe.Sha256))throw new InvalidDataException("Invalid source fingerprint.");
  }
  return result.Profiles;
 }
 public static string ManifestPath(string root,string pack){
  string manifest=Path.GetFileName(pack).Equals("assets-russian.pak",StringComparison.OrdinalIgnoreCase)?Manifest("ru"):Path.GetFileName(pack).Equals("assets-jpn.pak",StringComparison.OrdinalIgnoreCase)?Manifest("ja"):Path.GetFileName(pack).Equals("assets-asian.pak",StringComparison.OrdinalIgnoreCase)?Manifest("asian"):Manifest("western");
  if(File.Exists(pack)){
   var identity=new FileInfo(pack);string full=Path.GetFullPath(pack);long length=identity.Length,stamp=identity.LastWriteTimeUtc.Ticks;
   lock(known)if(known.TryGetValue(full,out var cached)&&cached.Bytes==length&&cached.Stamp==stamp)
    return Path.Combine(root,cached.Manifest);
   using var archive=ZipFile.OpenRead(pack);var entry=archive.GetEntry("catherine-pak.manifest")??throw new InvalidDataException("The package has no Catherine manifest.");
   if(entry.Length>512)throw new InvalidDataException("The package manifest is too large.");
   string text;using(var input=new StreamReader(entry.Open(),Encoding.ASCII))text=input.ReadToEnd();
   var line=text.Split('\n').FirstOrDefault(s=>s.StartsWith("ROMFS_SIZE ",StringComparison.Ordinal));
   if(line is null||!long.TryParse(line[11..],out long size))throw new InvalidDataException("The package has no valid RomFS size.");
   var profiles=Profiles(root);var sized=profiles.Where(p=>p.PackageBytes.Contains(length)).ToList();
   var profile=profiles.SingleOrDefault(p=>p.RomfsBytes==size);
   if(profiles.Count!=0){
    if(profile is null||sized.Count>0&&!sized.Contains(profile))throw new InvalidDataException("Package size and content identify incompatible game versions.");
    var block=archive.GetEntry(profile.RomfsProbeEntry)??throw new InvalidDataException("The package identity block is missing.");
    if(block.Length!=262144)throw new InvalidDataException("The package identity block has an invalid size.");
    using var bytes=block.Open();string hash=Convert.ToHexString(SHA256.HashData(bytes));
    if(!hash.Equals(profile.RomfsProbeSha256,StringComparison.OrdinalIgnoreCase))throw new InvalidDataException("The package files do not match its game version.");
    manifest=profile.Manifest;
   }else manifest=Manifest(size==JapaneseRomfsSize?"ja":size==AsianRomfsSize?"asian":"western");
   lock(known)known[full]=(length,stamp,manifest);
  }
  return Path.Combine(root,manifest);
 }
 // Identify versions with small module hashes and 64 KiB CPK fingerprints.
 // File-list completeness uses sizes here; the selected set is fully hashed by Installer.Scan.
 public static AssetManifest? DetectFolder(string root,string folder,CancellationToken cancel)=>DetectSources(root,new[]{folder},cancel);
 public static AssetManifest? DetectSources(string root,IEnumerable<string> folders,CancellationToken cancel){
  var manifests=Manifests.Select(n=>Path.Combine(root,n)).Where(File.Exists).Select(AssetManifest.Load).ToList();
  var profiles=Profiles(root);var files=new Dictionary<string,List<(string Path,long Size)>>(StringComparer.OrdinalIgnoreCase);
  var pending=new Stack<string>(folders.Where(Directory.Exists).Select(SourceDiscovery.Normalize));var visited=new HashSet<string>(OperatingSystem.IsWindows()?StringComparer.OrdinalIgnoreCase:StringComparer.Ordinal);
  var setRoots=new HashSet<string>(OperatingSystem.IsWindows()?StringComparer.OrdinalIgnoreCase:StringComparer.Ordinal);
  while(pending.Count>0){
   cancel.ThrowIfCancellationRequested();string directory=pending.Pop();if(!visited.Add(directory))continue;string[] entries;
   try{entries=Directory.GetFileSystemEntries(directory);}catch(UnauthorizedAccessException){continue;}
   foreach(string path in entries){
    cancel.ThrowIfCancellationRequested();FileAttributes attributes;try{attributes=File.GetAttributes(path);}catch(IOException){continue;}
    if((attributes&FileAttributes.ReparsePoint)!=0)continue;
    if((attributes&FileAttributes.Directory)!=0){
     if(Path.GetFileName(path).Equals("romfs",StringComparison.OrdinalIgnoreCase)||Path.GetFileName(path).Equals("exefs",StringComparison.OrdinalIgnoreCase)){
      setRoots.Add(directory);
      // A broad path must be resolved by setup before a profile can be locked.
      if(setRoots.Count>1)return null;
     }
     pending.Push(path);continue;
    }
    string name=Path.GetFileName(path);if(!files.TryGetValue(name,out var list))files[name]=list=new();
    list.Add((path,new FileInfo(path).Length));
   }
  }
  var mainHints=new HashSet<string>();var cpkHints=new HashSet<string>();
  if(files.TryGetValue("main",out var modules))foreach(var file in modules){
   var candidates=manifests.Select(m=>(Manifest:m,Input:m.Files.FirstOrDefault(f=>f.Path=="exefs/main"))).Where(v=>v.Input is not null&&v.Input.AcceptsSize(file.Size)).ToList();
   if(candidates.Count==0)continue;using var input=File.OpenRead(file.Path);string hash=Convert.ToHexString(SHA256.HashData(input));
   foreach(var candidate in candidates)if(candidate.Input!.Accepts(file.Size,hash))mainHints.Add(candidate.Manifest.Locale);
  }
  if(files.TryGetValue("Base.cpk",out var archives))foreach(var file in archives){
   foreach(var profile in profiles)foreach(var probe in profile.SourceProbes.Where(p=>p.Bytes==file.Size)){
    using var input=File.OpenRead(file.Path);byte[] prefix=new byte[probe.PrefixBytes];input.ReadExactly(prefix);
    if(Convert.ToHexString(SHA256.HashData(prefix)).Equals(probe.Sha256,StringComparison.OrdinalIgnoreCase))cpkHints.Add(profile.Id=="japanese"?"ja":profile.Id=="russian"?"ru":profile.Id);
   }
  }
  // The optional translation is selected only when all five patch inputs exist.
  var russian=manifests.FirstOrDefault(m=>m.Locale=="ru");
  bool translationComplete=russian!=null&&russian.Files.Where(f=>f.Kind=="translation").Count()==5&&russian.Files.Where(f=>f.Kind=="translation").All(required=>files.TryGetValue(Path.GetFileName(required.Path),out var matches)&&matches.Any(file=>{if(!required.AcceptsSize(file.Size))return false;cancel.ThrowIfCancellationRequested();using var input=File.OpenRead(file.Path);return required.Accepts(file.Size,Convert.ToHexString(SHA256.HashData(input)));}));
  if(!translationComplete){manifests.RemoveAll(m=>m.Locale=="ru");mainHints.Remove("ru");cpkHints.Remove("ru");}
  // Prefer a complete translation over the Western originals it is based on.
  manifests=manifests.OrderByDescending(m=>m.Locale=="ru").ToList();
  foreach(var manifest in manifests){
   if(!mainHints.Contains(manifest.Locale)||!cpkHints.Contains(manifest.Locale))continue;
   if(manifest.Files.All(required=>files.TryGetValue(Path.GetFileName(required.Path),out var matches)&&matches.Any(file=>required.AcceptsSize(file.Size)))){
    manifest.SourceComplete=true;return manifest;
   }
  }
  if(translationComplete&&cpkHints.Contains("ru"))return russian;
  var hints=(cpkHints.Count>0?cpkHints:mainHints).Distinct().ToList();
  if(hints.Count>1)throw new InvalidDataException("Several incomplete regional source sets were found. Supply one complete version, including update 1.0.1 for the Western release.");
  return manifests.FirstOrDefault(m=>hints.Contains(m.Locale));
 }
 public static string VerificationPath(string root,string pack){
  string full=Path.GetFullPath(pack);
  if(full.Equals(Path.Combine(Path.GetFullPath(root),"assets.pak"),OperatingSystem.IsWindows()?StringComparison.OrdinalIgnoreCase:StringComparison.Ordinal))return Path.Combine(root,"assets-verification.json");
  string key=OperatingSystem.IsWindows()?full.ToUpperInvariant():full;
  string id=Convert.ToHexString(SHA256.HashData(Encoding.UTF8.GetBytes(key))).ToLowerInvariant()[..12];
  string name=new(Path.GetFileNameWithoutExtension(pack).Where(c=>char.IsAsciiLetterOrDigit(c)||c is '-' or '_').Take(32).ToArray());
  return Path.Combine(root,$"assets-verification-{name}-{id}.json");
 }
 sealed record PackageRecord(string Path,string Profile,string Manifest,string Sha256,long Bytes,string Verification,string VerifiedUtc);
 sealed record Registry(int Version,List<PackageRecord> Packages);
 public static void Record(string root,string pack,AssetManifest manifest,string hash){
  string registry=Path.Combine(root,"assets-packages.json");
  using var gate=RegistryLock(registry+".lock");
  Registry current=File.Exists(registry)?JsonSerializer.Deserialize<Registry>(File.ReadAllText(registry))??throw new InvalidDataException("Asset package registry is empty."):new(1,new());
  if(current.Version!=1)throw new InvalidDataException("Unsupported asset package registry.");
  string full=Path.GetFullPath(pack);var comparison=OperatingSystem.IsWindows()?StringComparison.OrdinalIgnoreCase:StringComparison.Ordinal;
  var entries=current.Packages.Where(p=>!p.Path.Equals(full,comparison)).ToList();
  entries.Add(new(full,Id(manifest.Locale),manifest.SourcePath,hash,new FileInfo(pack).Length,VerificationPath(root,pack),DateTime.UtcNow.ToString("O")));
  string temporary=registry+"."+Guid.NewGuid().ToString("N")+".tmp";
  try{File.WriteAllText(temporary,JsonSerializer.Serialize(new Registry(1,entries.OrderBy(p=>p.Profile,StringComparer.Ordinal).ThenBy(p=>p.Path,StringComparer.Ordinal).ToList()),new JsonSerializerOptions{WriteIndented=true}));File.Move(temporary,registry,true);}
  finally{File.Delete(temporary);}
 }
 static FileStream RegistryLock(string path){
  for(int attempt=0;;attempt++){
   try{return new FileStream(path,FileMode.OpenOrCreate,FileAccess.ReadWrite,FileShare.None);}
   catch(IOException)when(attempt<200){Thread.Sleep(50);}
  }
 }
}
