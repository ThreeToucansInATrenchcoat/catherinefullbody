using System.IO.Compression;
using System.Security.Cryptography;
using System.Text.Json;
using Catherine.AssetSetup;

var root=Path.GetFullPath(args[0]);Directory.CreateDirectory(root);
void Check(bool value,string message){if(!value)throw new Exception(message);}
string Hash(string path)=>Convert.ToHexString(SHA256.HashData(File.ReadAllBytes(path))).ToLowerInvariant();
void Pack(string path,string locale){
 var layout=AssetManifest.Load(Path.Combine("Source/resources",AssetProfiles.Manifest(locale)));var blocks=new Dictionary<long,byte[]>();
 foreach(var segment in layout.RomfsMetadata){byte[] data=Convert.FromBase64String(segment.Data);long at=segment.Offset;int copied=0;while(copied<data.Length){long index=at/262144;if(!blocks.TryGetValue(index,out var block))blocks[index]=block=new byte[(int)Math.Min(262144,layout.RomfsSize-index*262144)];int within=(int)(at%262144),count=Math.Min(block.Length-within,data.Length-copied);data.AsSpan(copied,count).CopyTo(block.AsSpan(within));copied+=count;at+=count;}}
 using var zip=ZipFile.Open(path,ZipArchiveMode.Create);foreach(var pair in blocks){using var stream=zip.CreateEntry($"romfs/blocks/{pair.Key:D6}.bin").Open();stream.Write(pair.Value);}
 using(var stream=zip.CreateEntry("main.image").Open())stream.WriteByte(1);
 using var writer=new StreamWriter(zip.CreateEntry("catherine-pak.manifest").Open());writer.Write($"CATHERINE_PAK 1\nROMFS_SIZE {layout.RomfsSize}\n");
}
string western=Path.Combine(root,"assets.pak"),japanese=Path.Combine(root,"assets-jpn.pak");
Pack(western,"western");Pack(japanese,"ja");
AssetManifest Manifest(string path,string locale,string hash){var m=new AssetManifest{Version=1,Locale=locale,Files=new(){new(){Path="exefs/main",Size=1,Sha256=new string('0',64)}},PackageSha256=new(){hash}};File.WriteAllText(path,JsonSerializer.Serialize(m));return AssetManifest.Load(path);}
var wm=Manifest(Path.Combine(root,"assets-required.json"),"western",Hash(western));
var jm=Manifest(Path.Combine(root,"assets-required-jpn.json"),"ja",Hash(japanese));
void Remember(string path,AssetManifest manifest){using var file=File.OpenRead(path);var identity=PackageVerification.Begin(root,path,file);PackageVerification.Remember(root,path,manifest,file,identity,Hash(path),contentsVerified:true);}
Remember(western,wm);Remember(japanese,jm);
string wc=AssetProfiles.VerificationPath(root,western),jc=AssetProfiles.VerificationPath(root,japanese);
Check(wc!=jc&&File.Exists(wc)&&File.Exists(jc),"Packages need separate verification receipts.");
Check(PackageVerification.TryReuse(root,western,wm)&&PackageVerification.TryReuse(root,japanese,jm),"Each original receipt should be reusable.");
Check(!PackageVerification.TryReuse(root,western,jm)&&!PackageVerification.TryReuse(root,japanese,wm),"A receipt must reject the other profile manifest even when contents were fully verified.");
byte[] original=File.ReadAllBytes(wc);File.Copy(jc,wc,true);
Check(!PackageVerification.TryReuse(root,western,wm),"A Japanese receipt cannot verify the Western package.");File.WriteAllBytes(wc,original);
Check(PackageVerification.TryReuse(root,western,wm),"Rejecting a foreign receipt must not change the package.");
File.AppendAllText(jm.SourcePath,"\n ");
Check(!PackageVerification.TryReuse(root,japanese,jm)&&PackageVerification.TryReuse(root,western,wm),"Changing one profile invalidates only its own receipt.");
string renamed=Path.Combine(root,"renamed.pak");File.Copy(japanese,renamed);
Check(AssetProfiles.ManifestPath(root,renamed)==jm.SourcePath,"Existing package contents must identify its profile after a rename.");
Check(AssetProfiles.VerificationPath(root,renamed)!=jc,"Different package paths need separate receipts.");
Parallel.Invoke(()=>AssetProfiles.Record(root,western,wm,Hash(western)),()=>AssetProfiles.Record(root,japanese,jm,Hash(japanese)));
using var registry=JsonDocument.Parse(File.ReadAllText(Path.Combine(root,"assets-packages.json")));
var packages=registry.RootElement.GetProperty("Packages");
Check(packages.GetArrayLength()==2,"Concurrent records must preserve both packages.");
Check(packages.EnumerateArray().Select(p=>p.GetProperty("Profile").GetString()).Order().SequenceEqual(new[]{"japanese","western"}),"Registry profile IDs must remain distinct.");
Console.WriteLine("Separate package identity, verification, renamed-profile detection and concurrent registry checks passed.");
