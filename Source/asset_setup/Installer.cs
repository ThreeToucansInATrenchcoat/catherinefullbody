#if CATHERINE_NATIVE_SETUP
using JsonSerializer = Catherine.AssetSetup.SetupJson;
#endif
using System.IO.Compression;
using System.Security.Cryptography;
using System.Text;
using System.Text.Json;
namespace Catherine.AssetSetup;

sealed class Installer {
 readonly string root,pending;string pack;AssetManifest manifest;readonly bool profileLocked;string? detectedLocale;bool selectionLocked;readonly Action<ProgressState> progress;readonly CancellationToken cancel;
 readonly byte[] hashBuffer=new byte[1024*1024];
 readonly Dictionary<string,string> invalid=new(StringComparer.OrdinalIgnoreCase);
 readonly Dictionary<string,InputFile> missing;readonly bool headless;readonly Func<bool,string?> select;readonly Action<string> warn;
 bool folderMode;
 readonly Dictionary<string,string> locations=new(StringComparer.OrdinalIgnoreCase);
 readonly HashSet<string> sourceFolders=new(StringComparer.OrdinalIgnoreCase);
 public Installer(string root,string pack,bool headless,Action<ProgressState> progress,Func<bool,string?> select,Action<string> warn,CancellationToken cancel,bool forcePacked=false,AssetManifest? profile=null){this.root=Path.GetFullPath(root);this.pack=Path.GetFullPath(pack);pending=Path.Combine(root,"Pending");this.headless=headless;this.progress=progress;this.select=select;this.warn=warn;this.cancel=cancel;folderMode=!forcePacked&&AssetStorageSettings.FolderMode(this.root);manifest=profile??AssetManifest.Load(AssetProfiles.ManifestPath(this.root,this.pack));if(manifest.Locale=="ru")folderMode=false;profileLocked=profile!=null||File.Exists(this.pack)||(Path.GetFileName(this.pack).Equals("assets-jpn.pak",StringComparison.OrdinalIgnoreCase)||Path.GetFileName(this.pack).Equals("assets-asian.pak",StringComparison.OrdinalIgnoreCase));missing=manifest.Files.ToDictionary(x=>x.Path,StringComparer.OrdinalIgnoreCase);}
 void Report(string stage,string detail,double fraction){cancel.ThrowIfCancellationRequested();progress(new(stage,detail,Math.Clamp(fraction,0,1)));}
 bool Matches(string path,InputFile f){using var input=File.OpenRead(path);using var hash=IncrementalHash.CreateHash(HashAlgorithmName.SHA256);int n;while((n=input.Read(hashBuffer))!=0){cancel.ThrowIfCancellationRequested();hash.AppendData(hashBuffer,0,n);}return f.Accepts(input.Length,Convert.ToHexString(hash.GetHashAndReset()));}
 IEnumerable<string> Walk(string folder){
  var stack=new Stack<string>();stack.Push(folder);while(stack.Count>0){cancel.ThrowIfCancellationRequested();string dir=stack.Pop();string[] paths;try{paths=Directory.GetFileSystemEntries(dir);}catch(Exception e)when(e is IOException or UnauthorizedAccessException){warn("Could not scan the selected folder. "+e.Message);continue;}foreach(string p in paths){FileAttributes a;try{a=File.GetAttributes(p);}catch(IOException){continue;}if((a&FileAttributes.ReparsePoint)!=0)continue;if((a&FileAttributes.Directory)!=0)stack.Push(p);else yield return p;}}
 }
 public void Scan(string folder){
  if(!Directory.Exists(folder))return;folder=SourceDiscovery.Normalize(folder);
  var roots=SourceDiscovery.FindRoots(folder,progress,cancel);
  if(roots.Count>1)throw new InvalidDataException("Multiple extracted game sets were found. Select one set in setup instead of combining files from different folders.");
  if(roots.Count==1)folder=roots[0];
  var detected=profileLocked||selectionLocked&&manifest.Locale!="western"?null:AssetProfiles.DetectSources(root,sourceFolders.Append(folder),cancel);
  if(detected is not null){
   if(detected.SourceComplete)selectionLocked=true;
   if(detectedLocale is not null&&detectedLocale!=detected.Locale&&!detected.SourceComplete)throw new InvalidDataException("The selected source folders do not form one complete game version.");
   if(profileLocked&&detected.Locale!=manifest.Locale)throw new InvalidDataException("These files belong to another game version. Choose its profile when launching Catherine.");
   detectedLocale=detected.Locale;if(detected.Locale=="ru")folderMode=false;
   if(detected.Locale=="ru"&&pack.Equals(Path.Combine(root,"assets.pak"),StringComparison.OrdinalIgnoreCase))pack=Path.Combine(root,"assets-russian.pak");
   File.WriteAllText(Path.Combine(root,"assets-detected.json"),JsonSerializer.Serialize(new Dictionary<string,string>{{"Profile",AssetProfiles.Id(detected.Locale)},{"Source",folder},{"Package",pack},{"Detection","small source fingerprints"}}));
   if(detected.Locale!=manifest.Locale){
    var previous=sourceFolders.ToArray();manifest=detected;missing.Clear();invalid.Clear();locations.Clear();sourceFolders.Clear();foreach(var file in manifest.Files)missing.Add(file.Path,file);
    Report("Detected game version",manifest.Locale=="ru"?"Russian translation files":manifest.Locale=="ja"?"Japanese game files":manifest.Locale=="asian"?"Chinese / Korean game files":"North American / European game files",0);
    foreach(string source in previous)Scan(source);
   }
  }
  sourceFolders.Add(folder);File.WriteAllText(Path.Combine(root,"assets-sources.json"),JsonSerializer.Serialize(sourceFolders.Order(StringComparer.OrdinalIgnoreCase).ToArray()));var byName=missing.Values.GroupBy(f=>Path.GetFileName(f.Path),StringComparer.OrdinalIgnoreCase).ToDictionary(g=>g.Key,g=>g.ToList(),StringComparer.OrdinalIgnoreCase);
  foreach(string path in Walk(folder)){
   Report("Scanning files",Path.GetRelativePath(folder,path),(manifest.Files.Count-missing.Count)/(double)manifest.Files.Count);
   if(!byName.TryGetValue(Path.GetFileName(path),out var candidates))continue;long size=new FileInfo(path).Length;
   foreach(var f in candidates){
    if(!missing.ContainsKey(f.Path))continue;
    if(!f.AcceptsSize(size)){invalid.TryAdd(f.Path,$"Wrong size ({size:N0} bytes). Expected {string.Join(" or ",new[]{f.Size}.Concat(f.Alternatives.Select(v=>v.Size)).Select(n=>$"{n:N0}"))} bytes; the file may be truncated or from another version.");continue;}
    Report("Checking game files",f.Path,(manifest.Files.Count-missing.Count)/(double)manifest.Files.Count);
    try{if(!Matches(path,f)){invalid[f.Path]="Checksum mismatch: the file is damaged, modified, or from an unsupported game/update version.";continue;}}
    catch(Exception e)when(e is IOException or UnauthorizedAccessException){invalid[f.Path]="Cannot read file: "+e.Message;continue;}
    locations[f.Path]=Path.GetFullPath(path);missing.Remove(f.Path);invalid.Remove(f.Path);
   }
  }
 }
 public void Run(IEnumerable<string> sources,bool scanOnly=false){
  PackageUpdate.Recover(pack);
  var folder=new AssetFolder(root,manifest,progress,cancel);
  if(folderMode&&File.Exists(pack)){
   if(!scanOnly)folder.ExtractPackage(pack);
   return;
  }
  if(folder.IsReady&&(folderMode||!File.Exists(pack))){
   folder.Verify(full:!folderMode);
   if(scanOnly||folderMode)return;
   BuildFromFolder(folder);
   #if !CATHERINE_LINUX_SETUP
   Verify(contentVerified:true);
   #endif
   return;
  }
  if(!File.Exists(pack)){
   string saved=Path.Combine(root,"assets-sources.json");string[] previous=Array.Empty<string>();if(File.Exists(saved)){try{previous=JsonSerializer.Deserialize<string[]>(File.ReadAllText(saved))??previous;}catch(JsonException){}}
   Scan(pending);Scan(Path.Combine(root,"assets"));if(!OperatingSystem.IsWindows())Scan(Path.Combine(root,"Assets"));foreach(string source in previous.Concat(sources).Distinct(StringComparer.OrdinalIgnoreCase))Scan(source);
   while(missing.Count>0){
    bool update=missing.Values.All(f=>f.Kind=="update");string message=update?"Update files are required. Please select the folder containing your extracted update files.":"Game files are required. Please select the folder containing your extracted game files.";
    File.WriteAllText(Path.Combine(root,"assets-missing.txt"),message+Environment.NewLine+$"{missing.Count} of {manifest.Files.Count} required files are missing or invalid."+Environment.NewLine+string.Join(Environment.NewLine,missing.Keys.Order(StringComparer.Ordinal).Select(path=>path+" — "+(invalid.TryGetValue(path,out string? reason)?reason:"Missing"))));
    if(headless||scanOnly)throw new FileNotFoundException(message+" See assets-missing.txt.");warn(message);string? selected=select(update);if(selected==null)throw new OperationCanceledException();
    try{Scan(selected);}catch(Exception e)when(e is IOException or UnauthorizedAccessException){warn("Could not scan the selected folder. "+e.Message);}
   }
   string report=Path.Combine(root,"assets-missing.txt");if(File.Exists(report))File.Delete(report);if(scanOnly)return;
   if(folderMode){new AssetFolder(root,manifest,progress,cancel).InstallSources(locations);return;}
   Build();
  }
  if(!scanOnly)CompleteShaders();
  #if !CATHERINE_LINUX_SETUP
  Verify();
  #endif
 }
 void BuildFromFolder(AssetFolder folder){
  string temporary=pack+".rebuilding-"+Guid.NewGuid().ToString("N");
  try{
   var builder=new Installer(root,temporary,headless,progress,select,warn,cancel,forcePacked:true,profile:manifest);
   foreach(var input in manifest.Files.Where(f=>f.RomfsOffset>=0))builder.locations[input.Path]=folder.Resolve(input.Path);
   builder.Build(folder);builder.CompleteShaders(folder);
   using(var rebuilt=new PackageContents(temporary,manifest)){
    rebuilt.VerifyContent(cancel,progress);
    if(!folder.MatchesPadding(rebuilt.ReadPadding()))throw new InvalidDataException("Rebuilt RomFS padding differs from the extracted folder.");
   }
   cancel.ThrowIfCancellationRequested();File.Move(temporary,pack,false);
  }finally{
   foreach(string file in new[]{temporary,temporary+".building",temporary+".shader-update",temporary+".shader-update.tmp"})File.Delete(file);
  }
 }
 #if !CATHERINE_LINUX_SETUP
 void Verify(bool contentVerified=false){
  if(PackageVerification.TryReuse(root,pack,manifest))return;
  using var f=File.OpenRead(pack);var identity=PackageVerification.Begin(root,pack,f,manifest);
  PackageVerification.VerifyIntegrity(pack,cancel,progress);
  File.AppendAllText(Path.Combine(root,"assets-setup.log"),$"{DateTime.UtcNow:O} package CRC integrity check passed\n");
  PackageVerification.Remember(root,pack,manifest,f,identity,"",true);
 }
 #endif
 public void RunExtracted(string folder){
  if(File.Exists(pack))throw new IOException("assets.pak already exists. Restart the game to use the completed package.");
  folder=SourceDiscovery.Normalize(folder);
  // Only small module data is buffered; RomFS files are hashed as they enter the PAK.
  var source=new ExtractedSource(manifest,folder,progress,cancel);
  string temporary=pack+".installing-"+Guid.NewGuid().ToString("N");
  try{
   var builder=new Installer(root,temporary,true,progress,_=>null,warn,cancel,true,manifest);
   builder.Build(container:source);
   builder.CompleteShaders();
   cancel.ThrowIfCancellationRequested();File.Move(temporary,pack,false);
  }finally{
   foreach(string path in new[]{temporary,temporary+".building",temporary+".shader-update",temporary+".shader-update.tmp"})File.Delete(path);
   CleanShaderScratch(root);
  }
 }
 public void RunContainer(ContainerSource container){
  if(!container.Ready||container.Profile?.Locale!=manifest.Locale)throw new InvalidDataException("Select a compatible base game first.");
  if(File.Exists(pack)&&AssetManifest.Load(AssetProfiles.ManifestPath(root,pack)).Locale!=manifest.Locale)throw new IOException("A package for another region has already been built. Restart the game to finish preparing that package.");
  if(!File.Exists(pack))Build(container:container);CompleteShaders();
 }
 void Build(AssetFolder? folder=null,IGameAssetSource? container=null){
  Report("Preparing game modules","Preparing game modules for assets.pak",0);var modules=folder?.PreparedModules()??NsoImage.Prepare(manifest,locations,container?.ReadModules(cancel));
  var prepared=new Dictionary<string,string>(locations,StringComparer.OrdinalIgnoreCase);
  if(folder==null)foreach(var input in manifest.Files.Where(f=>f.Translation.Length!=0)){Report("Merging Russian language",input.Path,0);prepared[input.Path]=CpkTranslation.Prepare(input,locations,root,cancel);}
  string temp=pack+".building";Directory.CreateDirectory(Path.GetDirectoryName(pack)!);if(File.Exists(temp))File.Delete(temp);
  try{
   using(var output=new FileStream(temp,FileMode.CreateNew,FileAccess.ReadWrite,FileShare.None,1024*1024))using(var zip=new ZipArchive(output,ZipArchiveMode.Create,true,Encoding.UTF8)){
    var records=new List<(string name,long size,uint crc,ushort method)>();
    void Add(string name,byte[] bytes,bool store=false){cancel.ThrowIfCancellationRequested();var e=zip.CreateEntry(name,store?CompressionLevel.NoCompression:CompressionLevel.Fastest);e.LastWriteTime=new DateTimeOffset(1980,1,1,0,0,0,TimeSpan.Zero);using(var s=e.Open())s.Write(bytes);records.Add((name,bytes.Length,Crc.Compute(bytes),(ushort)(store?0:8)));}
    foreach(var spec in manifest.Modules)Add(spec.Name+".image",modules[spec.Name]);
    if(manifest.OriginalMainSha256.Length!=0)Add("western/main.image",modules["western/main"]);
    if(manifest.Locale=="ru"&&manifest.Files.Any(f=>f.OriginalRomfsOffset>=0)){
     var archives=manifest.Files.Where(f=>f.OriginalRomfsOffset>=0).OrderBy(f=>f.OriginalRomfsOffset).ToArray();
     if(archives.Length!=5)throw new InvalidDataException("Russian archive layout needs all five original archives.");
     using var layout=new MemoryStream();using(var writer=new BinaryWriter(layout,Encoding.ASCII,true)){
      writer.Write(Encoding.ASCII.GetBytes("CTHRMAP1"));writer.Write(1u);writer.Write((uint)archives.Length);
      foreach(var archive in archives){writer.Write((ulong)archive.OriginalRomfsOffset);writer.Write((ulong)archive.Size);writer.Write((ulong)archive.RomfsOffset);}
     }
     Add("catherine/russian-archive-layout.bin",layout.ToArray());
    }
    if(manifest.Locale=="asian"&&folder==null)Add(RegionalAssets.Entry,container==null?RegionalAssets.Create(locations["exefs/main"]):RegionalAssets.Create(container.ReadModules(cancel)["exefs/main"]));
    var metadata=(container!=null?RomfsLayout.ForSizes(manifest,container.InputLengths(cancel)):folder==null?RomfsLayout.ForInputs(manifest,prepared):manifest.RomfsMetadata).Concat(folder?.Padding??Enumerable.Empty<MetadataSegment>());
    var ranges=manifest.Files.Where(f=>f.RomfsOffset>=0).Select(f=>(offset:f.RomfsOffset,length:f.PackageSize,path:container==null?prepared[f.Path]:f.Path,data:(byte[]?)null)).Concat(metadata.Select(m=>(m.Offset,(long)Convert.FromBase64String(m.Data).Length,"",(byte[]?)Convert.FromBase64String(m.Data)))).OrderBy(r=>r.Item1).ToList();
    byte[] block=new byte[262144],copy=new byte[262144];int used=0,index=0;long position=0;
    string currentInput="";
    void Feed(ReadOnlySpan<byte> data){while(!data.IsEmpty){int n=Math.Min(block.Length-used,data.Length);data[..n].CopyTo(block.AsSpan(used));used+=n;position+=n;data=data[n..];if(used==block.Length){Add($"romfs/blocks/{index++:D6}.bin",block,position>=2718562544&&position<14940185280);used=0;Report("Building assets.pak",$"{currentInput} — {position/(1024*1024):N0} / {manifest.RomfsSize/(1024*1024):N0} MB",position/(double)manifest.RomfsSize);}}}
    void Zeros(long count){Array.Clear(copy);while(count>0){int n=(int)Math.Min(count,copy.Length);Feed(copy.AsSpan(0,n));count-=n;}}
    var containerFiles=container==null?null:manifest.Files.ToDictionary(f=>f.Path,StringComparer.Ordinal);
    foreach(var range in ranges){
     currentInput=range.Item3;
     if(range.Item1<position&&range.Item2>0)throw new InvalidDataException("Overlapping RomFS layout.");
     if(range.Item1>position)Zeros(range.Item1-position);
     if(range.Item4!=null){Feed(range.Item4);continue;}
     using var input=container==null?File.OpenRead(range.Item3):container.OpenFile(range.Item3);
     using var hash=container==null?null:IncrementalHash.CreateHash(HashAlgorithmName.SHA256);
     int count;
     while((count=input.Read(copy))>0){cancel.ThrowIfCancellationRequested();hash?.AppendData(copy,0,count);Feed(copy.AsSpan(0,count));}
     if(hash!=null&&!containerFiles![range.Item3].Accepts(input.Length,Convert.ToHexString(hash.GetHashAndReset())))
      throw new InvalidDataException("Game file checksum mismatch: "+range.Item3);
    }
    Zeros(manifest.RomfsSize-position);if(used>0)Add($"romfs/blocks/{index:D6}.bin",block[..used]);
    if(folder!=null)foreach(string name in folder.ExtraEntries.Where(n=>!n.StartsWith("spirv/",StringComparison.Ordinal)))Add(name,File.ReadAllBytes(folder.Resolve(name)));
    using var directory=new MemoryStream();using(var writer=new BinaryWriter(directory,Encoding.UTF8,true))foreach(var r in records.OrderBy(r=>r.name,StringComparer.Ordinal)){byte[] name=Encoding.ASCII.GetBytes(r.name);writer.Write((ushort)name.Length);writer.Write(name);writer.Write((ulong)r.size);writer.Write(r.crc);writer.Write(r.method);}
    string text=$"CATHERINE_PAK 1\nROMFS_SIZE {manifest.RomfsSize}\nBLOCK_SIZE 262144\nENTRY_COUNT {records.Count}\nDIRECTORY_CRC32 {Crc.Compute(directory.ToArray()):x8}\n";Add("catherine-pak.manifest",Encoding.ASCII.GetBytes(text));
   }
   File.Move(temp,pack,false);
  }catch{if(File.Exists(temp))File.Delete(temp);throw;}
 }
 public void EnsureShaders()=>CompleteShaders();
 void CompleteShaders(AssetFolder? folder=null){
  try{CompleteShadersCore(folder);}
  finally{if(folder==null)CleanShaderScratch(root);}
 }
 internal static void CleanShaderScratch(string root){
  string work=Path.Combine(Path.GetFullPath(root),"assets-setup-work"),shaders=Path.Combine(work,"GeneratedShaders");
  // Delete only our transient shader output, never a folder-mode installation.
  if(Directory.Exists(work)&&(File.GetAttributes(work)&FileAttributes.ReparsePoint)!=0)throw new IOException("Shader work directory must not be a link.");
  if(Directory.Exists(shaders))Directory.Delete(shaders,true);
  if(Directory.Exists(work)&&!Directory.EnumerateFileSystemEntries(work).Any())Directory.Delete(work);
 }
 void CompleteShadersCore(AssetFolder? folder){
  using(var zip=ZipFile.OpenRead(pack)){
   if(zip.GetEntry("spirv/results.tsv") is {Length:>0}&&manifest.Shaders.All(s=>zip.GetEntry("spirv/"+s.Hash+".spv") is {Length:>0}))return;
  }
  Report("Generating Vulkan shaders","Reading shader sources from assets.pak",0);
  string shaderDir=folder?.ShaderPath??Path.Combine(root,"assets-setup-work","GeneratedShaders");Directory.CreateDirectory(shaderDir);
  if(folder==null)Shaders.Generate(manifest,pack,shaderDir,progress,cancel);
  Report("Saving Vulkan shaders","Adding completed shaders to assets.pak",0);
  // Translation/cancellation happens before touching the archive. The suffix
  // update preserves all module and RomFS bytes; recovery restores its footer.
  PackageUpdate.Append(pack,(zip,methods)=>{
   foreach(var entry in zip.Entries.Where(e=>e.FullName.StartsWith("spirv/",StringComparison.Ordinal)||e.FullName=="catherine-pak.manifest").ToArray())entry.Delete();
   var records=zip.Entries.Select(e=>(name:e.FullName,size:e.Length,crc:e.Crc32,method:methods[e.FullName])).ToList();
   void Add(string name,byte[] bytes){var entry=zip.CreateEntry(name,CompressionLevel.Fastest);entry.LastWriteTime=new DateTimeOffset(1980,1,1,0,0,0,TimeSpan.Zero);using(var stream=entry.Open())stream.Write(bytes);records.Add((name,bytes.Length,Crc.Compute(bytes),8));}
   var shaderNames=manifest.Shaders.Select(s=>"spirv/"+s.Hash+".spv").Concat(folder?.ExtraEntries.Where(n=>n.StartsWith("spirv/",StringComparison.Ordinal))??Enumerable.Empty<string>()).Distinct(StringComparer.Ordinal);
   foreach(string name in shaderNames.Order(StringComparer.Ordinal))Add(name,File.ReadAllBytes(folder!=null?folder.Resolve(name):Path.Combine(shaderDir,name[6..])));
   Add("spirv/results.tsv",File.ReadAllBytes(Path.Combine(shaderDir,"results.tsv")));
   using var directory=new MemoryStream();using(var writer=new BinaryWriter(directory,Encoding.UTF8,true))foreach(var record in records.OrderBy(r=>r.name,StringComparer.Ordinal)){byte[] name=Encoding.ASCII.GetBytes(record.name);writer.Write((ushort)name.Length);writer.Write(name);writer.Write((ulong)record.size);writer.Write(record.crc);writer.Write(record.method);}
   Add("catherine-pak.manifest",Encoding.ASCII.GetBytes($"CATHERINE_PAK 1\nROMFS_SIZE {manifest.RomfsSize}\nBLOCK_SIZE 262144\nENTRY_COUNT {records.Count}\nDIRECTORY_CRC32 {Crc.Compute(directory.ToArray()):x8}\n"));
  });
  Report("Saving Vulkan shaders","Vulkan shaders are ready",1);
 }
}
static class Crc {
 static readonly uint[] Table=Enumerable.Range(0,256).Select(n=>{uint c=(uint)n;for(int i=0;i<8;i++)c=c%2!=0?0xedb88320^(c>>1):c>>1;return c;}).ToArray();
 public static uint Compute(ReadOnlySpan<byte> bytes){uint c=uint.MaxValue;foreach(byte b in bytes)c=Table[(c^b)&255]^(c>>8);return ~c;}
 public static uint Update(uint c,ReadOnlySpan<byte> bytes){foreach(byte b in bytes)c=Table[(c^b)&255]^(c>>8);return c;}
}
