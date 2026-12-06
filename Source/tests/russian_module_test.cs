using Catherine.AssetSetup;
using System.Security.Cryptography;

var root=Path.GetFullPath(args[0]);var source=Path.GetFullPath(args[1]);
var manifest=AssetManifest.Load(Path.Combine(root,"Source/resources/assets-required-russian.json"));
var paths=manifest.Modules.ToDictionary(m=>"exefs/"+m.Name,m=>Path.Combine(source,"exefs",m.Name));
paths[manifest.Modules[0].Patch]=Directory.GetFiles(Path.Combine(source,"patch"),"*.ips",SearchOption.AllDirectories).Single();
var original=File.ReadAllBytes(paths["exefs/main"]);string before=Convert.ToHexString(SHA256.HashData(original));
var images=NsoImage.Prepare(manifest,paths);
var western=AssetManifest.Load(Path.Combine(root,"Source/resources/assets-required.json"));
var baseline=NsoImage.Prepare(western,paths);
if(!images["main"].AsSpan(0,0x5ca000).SequenceEqual(baseline["main"].AsSpan(0,0x5ca000)))throw new Exception("Translation changed compiled code.");
foreach(string name in new[]{"subsdk0","subsdk1","sdk"})if(!images[name].AsSpan().SequenceEqual(baseline[name]))throw new Exception("Translation changed another module.");
var raw=new NsoImage(paths["exefs/main"],63758336).Image;
foreach(var patch in new[]{new byte[]{80,65,84,67,72,0,1,0,0,1,1,69,79,70},new byte[]{80,65,84,67,72,0,1},new byte[]{80,65,84,67,72,69,79,70,0}}){
 bool rejected=false;try{NsoTranslation.Apply(original,raw,patch);}catch(InvalidDataException){rejected=true;}
 if(!rejected)throw new Exception("Unsafe IPS accepted.");
}
if(Convert.ToHexString(SHA256.HashData(File.ReadAllBytes(paths["exefs/main"])))!=before)throw new Exception("Source executable was rewritten.");
Console.WriteLine("PASS: all translated module hashes, unchanged code/SDKs/source executable, rejected code writes/truncated IPS/trailers.");
