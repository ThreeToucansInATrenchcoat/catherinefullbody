using System.Security.Cryptography;
namespace Catherine.AssetSetup;
// Extract verified embedded captions from the user-supplied regional executable.
static class RegionalAssets {
 public const string Entry="regional/asian-text.bin";
 public const int Size=9320;
 public const string Sha256="3a61702b93897f083bc6572615291c0217f065593222f4c56d69edf82684812d";
 public static byte[] Create(string main)=>Create(File.ReadAllBytes(main));
 public static byte[] Create(byte[] raw){
  if(raw.Length!=6540278||Convert.ToHexString(SHA256.HashData(raw)).ToLowerInvariant()!="b29003ecdae556e711badbd68f0e7f58fa5605617820b3018a95e65dd3cc50fc")throw new InvalidDataException("Incorrect Asian source module.");
  var image=new NsoImage(raw,63758336,normalize:false).Image;using var output=new MemoryStream();
  output.Write(image.AsSpan(9418592,132));
  output.Write(image.AsSpan(9418444,144));
  output.Write(image.AsSpan(9479136,4124));
  output.Write(image.AsSpan(9474172,4920));
  var result=output.ToArray();Verify(result);return result;
 }
 public static void Verify(byte[] data){if(data.Length!=Size||!Convert.ToHexString(SHA256.HashData(data)).Equals(Sha256,StringComparison.OrdinalIgnoreCase))throw new InvalidDataException("Asian embedded text does not match the verified game version.");}
}
