using Catherine.AssetSetup;
using System.IO.Compression;
using System.Security.Cryptography;
using System.Text.Json;

var root=Path.GetFullPath(args[0]);Directory.CreateDirectory(root);
string Hash(byte[] bytes)=>Convert.ToHexString(SHA256.HashData(bytes)).ToLowerInvariant();
void Save(string path,object value)=>File.WriteAllText(Path.Combine(root,path),JsonSerializer.Serialize(value));
void Check(bool ok,string message){if(!ok)throw new Exception(message);}
var source=Path.Combine(root,"extracted");Directory.CreateDirectory(Path.Combine(source,"exefs"));Directory.CreateDirectory(Path.Combine(source,"romfs","data"));
var main=Enumerable.Repeat((byte)1,128).ToArray();var westernBase=Enumerable.Repeat((byte)2,128).ToArray();var russianBase=Enumerable.Repeat((byte)3,144).ToArray();
InputFile FileSpec(string path,byte[] bytes,string kind="game")=>new(){Path=path,Size=bytes.Length,Sha256=Hash(bytes),Kind=kind};
var western=new AssetManifest{Version=1,Files=new(){FileSpec("exefs/main",main),FileSpec("romfs/data/Base.cpk",westernBase)}};
var russian=new AssetManifest{Version=1,Locale="ru",Files=new(){FileSpec("exefs/main",main)}};
string[] names={"Base.cpk","Keyfree.cpk","Model.cpk","Puzzle.cpk","translation.ips"};
var payloads=names.Select((n,i)=>i==0?russianBase:Enumerable.Repeat((byte)(10+i),160+i).ToArray()).ToArray();
for(int i=0;i<names.Length;i++)russian.Files.Add(FileSpec("patch/"+names[i],payloads[i],"translation"));
Save("assets-required.json",western);Save("assets-required-russian.json",russian);
var identity=Enumerable.Repeat((byte)4,262144).ToArray();
object Profile(string id,string manifest,long bytes,byte[] probe)=>new{id,manifest,romfsBytes=bytes,romfsProbeEntry="romfs/blocks/000000.bin",romfsProbeSha256=Hash(identity),packageBytes=Array.Empty<long>(),sourceProbes=new[]{new{name="Base.cpk",bytes=probe.Length,prefixBytes=64,sha256=Hash(probe[..64])}}};
Save("assets-profiles.json",new{profiles=new[]{Profile("western","assets-required.json",1024,westernBase),Profile("russian","assets-required-russian.json",2048,russianBase)}});
File.WriteAllBytes(Path.Combine(source,"exefs/main"),main);File.WriteAllBytes(Path.Combine(source,"romfs/data/Base.cpk"),westernBase);
string Detect()=>AssetProfiles.DetectFolder(root,source,CancellationToken.None)?.Locale??"none";
Check(Detect()=="western","An ordinary Western extraction must remain Western.");
var patch=Path.Combine(source,"patch");Directory.CreateDirectory(patch);
for(int i=0;i<4;i++)File.WriteAllBytes(Path.Combine(patch,names[i]),payloads[i]);
Check(Detect()=="western","Four archives without the IPS must fall back to Western.");
File.WriteAllBytes(Path.Combine(patch,names[4]),payloads[4]);
Check(Detect()=="ru","A complete patch/ must select Russian while keeping Western originals.");
var corrupt=(byte[])payloads[4].Clone();corrupt[0]^=1;File.WriteAllBytes(Path.Combine(patch,names[4]),corrupt);
Check(Detect()=="western","A same-size invalid IPS must not select Russian.");
File.WriteAllBytes(Path.Combine(patch,names[4]),payloads[4]);File.Delete(Path.Combine(patch,names[2]));
Check(Detect()=="western","A missing archive must fall back to Western.");
File.WriteAllBytes(Path.Combine(patch,names[2]),payloads[2]);
using(var zip=ZipFile.Open(Path.Combine(root,"renamed.pak"),ZipArchiveMode.Create)){
 using(var writer=new StreamWriter(zip.CreateEntry("catherine-pak.manifest").Open()))writer.Write("CATHERINE_PAK 1\nROMFS_SIZE 2048\n");
 using(var writer=zip.CreateEntry("romfs/blocks/000000.bin").Open())writer.Write(identity);
}
Check(AssetProfiles.ManifestPath(root,Path.Combine(root,"renamed.pak"))==Path.Combine(root,"assets-required-russian.json"),"Russian identity must survive renaming the package.");
Check(File.ReadAllBytes(Path.Combine(source,"exefs/main")).AsSpan().SequenceEqual(main)&&File.ReadAllBytes(Path.Combine(source,"romfs/data/Base.cpk")).AsSpan().SequenceEqual(westernBase),"Detection must preserve all originals.");
Console.WriteLine("PASS: five-file Russian detection, incomplete/corrupt fallback, unchanged Western inputs, renamed package identity.");
