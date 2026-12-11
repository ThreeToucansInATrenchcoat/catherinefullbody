#if CATHERINE_NATIVE_SETUP
using JsonSerializer = Catherine.AssetSetup.SetupJson;
#endif
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text.Json;
using Microsoft.Win32.SafeHandles;
namespace Catherine.AssetSetup;

static class PackageVerification {
 [StructLayout(LayoutKind.Sequential)]struct FileInfo {public uint Attributes,CreationLow,CreationHigh,AccessLow,AccessHigh,WriteLow,WriteHigh,Volume,SizeHigh,SizeLow,Links,IndexHigh,IndexLow;}
 [StructLayout(LayoutKind.Sequential)]struct BasicInfo {public long Creation,Access,Write,Change;public uint Attributes;}
 [DllImport("kernel32.dll",SetLastError=true)]static extern bool GetFileInformationByHandle(SafeFileHandle file,out FileInfo info);
 [DllImport("kernel32.dll",SetLastError=true)]static extern bool GetFileInformationByHandleEx(SafeFileHandle file,int kind,out BasicInfo info,uint size);
 internal record Identity(string Path,uint Volume,ulong FileId,long Length,long Write,long Change,string Manifest);
 internal record Cache(Identity File,string Sha256,bool ContentsVerified=false,int PolicyVersion=0);
 static Identity Identify(string path,string manifest,FileStream file){
  if(!GetFileInformationByHandle(file.SafeFileHandle,out var id)||!GetFileInformationByHandleEx(file.SafeFileHandle,0,out var basic,(uint)Marshal.SizeOf<BasicInfo>()))throw new IOException("Cannot identify assets.pak for verification.");
  return new(System.IO.Path.GetFullPath(path),id.Volume,((ulong)id.IndexHigh<<32)|id.IndexLow,file.Length,basic.Write,basic.Change,Convert.ToHexString(SHA256.HashData(File.ReadAllBytes(manifest))));
 }
 static string CachePath(string root,string pack)=>AssetProfiles.VerificationPath(root,pack);
 public static bool TryReuse(string root,string pack,AssetManifest manifest){
  if(!File.Exists(pack)||!File.Exists(CachePath(root,pack)))return false;
  try{
   if(new System.IO.FileInfo(CachePath(root,pack)).Length>65536)return false;
   var cache=JsonSerializer.Deserialize<Cache>(File.ReadAllText(CachePath(root,pack)));if(cache?.File==null||cache.PolicyVersion!=2||!cache.ContentsVerified)return false;
   using var file=File.OpenRead(pack);if(Identify(pack,manifest.SourcePath,file)!=cache.File)return false;
   AssetProfiles.Record(root,pack,manifest,cache.Sha256);
   File.AppendAllText(System.IO.Path.Combine(root,"assets-setup.log"),$"{DateTime.UtcNow:O} cached package integrity check: unchanged file identity\n");return true;
  }catch(Exception e)when(e is IOException or UnauthorizedAccessException or JsonException){return false;}
 }
 public static Identity Begin(string root,string pack,FileStream file,AssetManifest? profile=null)=>Identify(pack,profile?.SourcePath??AssetProfiles.ManifestPath(root,pack),file);
 public static void Remember(string root,string pack,AssetManifest manifest,FileStream file,Identity before,string hash,bool contentsVerified=false){
  if(!contentsVerified||before!=Identify(pack,manifest.SourcePath,file))return;
  try{string path=CachePath(root,pack),temp=path+"."+Environment.ProcessId+".tmp";File.WriteAllText(temp,JsonSerializer.Serialize(new Cache(before,hash,true,2)));File.Move(temp,path,true);AssetProfiles.Record(root,pack,manifest,hash);}catch(Exception e)when(e is IOException or UnauthorizedAccessException){}
 }
 public static void VerifyIntegrity(string pack,CancellationToken cancel,Action<ProgressState> report){
  using var file=File.OpenRead(pack);
  var methods=PackageUpdate.Directory(file,false).Methods;file.Position=0;
  using var zip=new System.IO.Compression.ZipArchive(file,System.IO.Compression.ZipArchiveMode.Read,true);
  var names=new HashSet<string>(StringComparer.OrdinalIgnoreCase);
  var manifestEntry=zip.GetEntry("catherine-pak.manifest")??throw new InvalidDataException("The package manifest is missing.");
  if(manifestEntry.Length>512)throw new InvalidDataException("The package manifest is too large.");
  string manifestText;using(var reader=new StreamReader(manifestEntry.Open()))manifestText=reader.ReadToEnd();
  string? sizeLine=manifestText.Split('\n').FirstOrDefault(l=>l.StartsWith("ROMFS_SIZE ",StringComparison.Ordinal));
  if(sizeLine==null||!long.TryParse(sizeLine[11..],out long romfsSize)||romfsSize<=0)throw new InvalidDataException("Invalid package RomFS layout.");
  using var directory=new MemoryStream();using(var writer=new BinaryWriter(directory,System.Text.Encoding.UTF8,true))
   foreach(var entry in zip.Entries.Where(e=>e.FullName!="catherine-pak.manifest").OrderBy(e=>e.FullName,StringComparer.Ordinal)){
    if(!methods.TryGetValue(entry.FullName,out ushort method))throw new InvalidDataException("Invalid package directory.");
    byte[] name=System.Text.Encoding.ASCII.GetBytes(entry.FullName);writer.Write((ushort)name.Length);writer.Write(name);writer.Write((ulong)entry.Length);writer.Write(entry.Crc32);writer.Write(method);
   }
  string expected=$"CATHERINE_PAK 1\nROMFS_SIZE {romfsSize}\nBLOCK_SIZE 262144\nENTRY_COUNT {zip.Entries.Count-1}\nDIRECTORY_CRC32 {Crc.Compute(directory.ToArray()):x8}\n";
  if(manifestText!=expected)throw new InvalidDataException("Package manifest/directory mismatch.");
  long total=zip.Entries.Sum(e=>e.Length),done=0;byte[] buffer=new byte[1024*1024];
  foreach(var entry in zip.Entries){
   cancel.ThrowIfCancellationRequested();
   if(!AssetManifest.SafeRelative(entry.FullName)||!names.Add(entry.FullName)||!methods.TryGetValue(entry.FullName,out ushort method)||method is not(0 or 8))throw new InvalidDataException("Invalid asset package directory.");
   uint crc=uint.MaxValue;long count=0;using var input=entry.Open();int n;
   while((n=input.Read(buffer))!=0){cancel.ThrowIfCancellationRequested();crc=Crc.Update(crc,buffer.AsSpan(0,n));count+=n;done+=n;report(new("Checking package for corruption",entry.FullName,done/(double)Math.Max(1,total)));}
   if(count!=entry.Length||~crc!=entry.Crc32)throw new InvalidDataException("Corrupt package entry: "+entry.FullName);
  }
 }
}
