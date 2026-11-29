using System.Diagnostics;
using System.IO.Compression;
using System.Security.Cryptography;
using System.Text.Json;
using System.Text.Json.Nodes;
using Catherine.AssetSetup;

string root=Path.GetFullPath(args[0]),repository=Path.GetFullPath(args[1]);Directory.CreateDirectory(root);
foreach(string file in new[]{"assets-required.json","assets-required-jpn.json","assets-profiles.json"})File.Copy(Path.Combine(repository,"Source/resources",file),Path.Combine(root,file));
void Check(bool value,string message){if(!value)throw new Exception(message);}
var watch=Stopwatch.StartNew();
string western=AssetProfiles.ManifestPath(root,Path.Combine(repository,"Build/assets.pak"));long westernMs=watch.ElapsedMilliseconds;watch.Restart();
string japanese=AssetProfiles.ManifestPath(root,Path.Combine(repository,"Build/Japanese/assets-jpn.pak"));long japaneseMs=watch.ElapsedMilliseconds;
Check(western.EndsWith("assets-required.json")&&japanese.EndsWith("assets-required-jpn.json"),"Existing packages must match their content fingerprints.");
watch.Restart();var west=AssetProfiles.DetectFolder(root,"C:/catherine/diff",CancellationToken.None);long westSourceMs=watch.ElapsedMilliseconds;watch.Restart();
var japan=AssetProfiles.DetectFolder(root,"C:/catherine/jpn",CancellationToken.None);long japaneseSourceMs=watch.ElapsedMilliseconds;
Check(west?.Locale=="western"&&japan?.Locale=="ja","Source sets must identify their own profile.");
var partial=Path.Combine(root,"romfs-only");Directory.CreateDirectory(partial);
string source="C:/catherine/jpn/romfs/data/Base.cpk",copy=Path.Combine(partial,"Base.cpk");
using(var input=File.OpenRead(source))using(var output=File.Create(copy)){byte[] prefix=new byte[65536];input.ReadExactly(prefix);output.Write(prefix);output.SetLength(new FileInfo(source).Length);}
Check(AssetProfiles.DetectFolder(root,partial,CancellationToken.None)?.Locale=="ja","A bounded prefix must identify RomFS-only sources.");
using(var stream=File.Open(copy,FileMode.Open,FileAccess.Write)){stream.WriteByte(0);}
Check(AssetProfiles.DetectFolder(root,partial,CancellationToken.None)is null,"A matching filename and size are insufficient after a fingerprint changes.");
string mixed=Path.Combine(root,"mixed");Directory.CreateDirectory(Path.Combine(mixed,"a"));Directory.CreateDirectory(Path.Combine(mixed,"b"));
File.Copy("C:/catherine/diff/exefs/main",Path.Combine(mixed,"a/main"));File.Copy("C:/catherine/jpn/exefs/main",Path.Combine(mixed,"b/main"));
bool rejected=false;try{AssetProfiles.DetectFolder(root,mixed,CancellationToken.None);}catch(InvalidDataException){rejected=true;}Check(rejected,"Mixed game versions must be rejected.");
// A well-formed package with a plausible version declaration still needs the
// actual small RomFS fingerprint, even when its byte length is catalogued.
string fake=Path.Combine(root,"fake.pak");
using(var zip=ZipFile.Open(fake,ZipArchiveMode.Create)){
 using(var writer=new StreamWriter(zip.CreateEntry("catherine-pak.manifest").Open()))writer.Write("CATHERINE_PAK 1\nROMFS_SIZE 12277427360\n");
 using(var block=zip.CreateEntry("romfs/blocks/000000.bin").Open())block.Write(new byte[262144]);
}
var metadata=JsonNode.Parse(File.ReadAllText(Path.Combine(root,"assets-profiles.json")))!;
var japaneseProfile=metadata["profiles"]!.AsArray().Single(p=>p!["id"]!.GetValue<string>()=="japanese")!;
japaneseProfile["packageBytes"]!.AsArray().Add(new FileInfo(fake).Length);
File.WriteAllText(Path.Combine(root,"assets-profiles.json"),metadata.ToJsonString());
rejected=false;try{AssetProfiles.ManifestPath(root,fake);}catch(InvalidDataException){rejected=true;}Check(rejected,"The small package content check must reject an incorrect block.");
File.WriteAllText(Path.Combine(root,"result.json"),JsonSerializer.Serialize(new{Passed=true,WesternPackageMilliseconds=westernMs,JapanesePackageMilliseconds=japaneseMs,WesternSourceMilliseconds=westSourceMs,JapaneseSourceMilliseconds=japaneseSourceMs,RomfsOnlyDetected=true,MixedSourcesRejected=true,PackageFingerprintRejected=true}));
Console.WriteLine(File.ReadAllText(Path.Combine(root,"result.json")));
