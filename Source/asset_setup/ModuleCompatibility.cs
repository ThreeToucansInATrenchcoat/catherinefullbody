using System.IO.Compression;
using System.Security.Cryptography;

namespace Catherine.AssetSetup;

/* Convert the verified alternate NSO before reading its dynamic symbols or
   relocations: its exported addresses also affect the SDK modules. The delta
   contains XOR corrections, not a replacement executable. Both paths must
   still pass every canonical relocated-module hash in NsoImage.Prepare. */
static class ModuleCompatibility {
 const int MainSize=63758336;
 const string FileHash="0d52cea4fd3cf1d7e88bf143a89e5579bf699f7db0ece365a54380b50d6e2879";
 const string InputImageHash="ff27ac30148d465d2fa97633ced412ac06699da66ba541ea09ade5f4bde00b07";
 const string OutputImageHash="a556418d928110d4de01d1b849032d7cbbbd6169e64e2f9cde4ec1adc250830f";
 static string Hash(ReadOnlySpan<byte> data)=>Convert.ToHexString(SHA256.HashData(data)).ToLowerInvariant();
 public static bool Normalize(ReadOnlySpan<byte> nso,byte[] image){
  if(nso.Length==6379512&&Hash(nso)=="066cf25a84c67ed3429d255054408d728b527ea1d450bfb653cf945064109a9d"){
   NormalizeJapanese(image);return true;
  }
  if(nso.Length==6540278&&Hash(nso)=="b29003ecdae556e711badbd68f0e7f58fa5605617820b3018a95e65dd3cc50fc"){
   NormalizeRegional(image,"971bf68f8b4944da5e16e94f1e4170bc4dc0a57d8d4368544c096cd4c5ca3198","MainAsian","Chinese / Korean");return true;
  }
  if(nso.Length!=7318119||Hash(nso)!=FileHash)return false;
  if(image.Length!=MainSize||Hash(image)!=InputImageHash)throw new InvalidDataException("Alternate main has an unexpected module image.");
  using var resource=typeof(ModuleCompatibility).Assembly.GetManifestResourceStream("Catherine.AssetSetup.Compatibility.Main93a79c77")??throw new InvalidDataException("Alternate main compatibility data is missing.");
  using var delta=new ZLibStream(resource,CompressionMode.Decompress);
  byte[] block=new byte[65536];int position=0;
  while(position<image.Length){
   int count=delta.Read(block,0,Math.Min(block.Length,image.Length-position));
   if(count==0)throw new InvalidDataException("Alternate main compatibility data is truncated.");
   for(int i=0;i<count;i++)image[position+i]^=block[i];
   position+=count;
  }
  if(delta.ReadByte()!=-1||Hash(image)!=OutputImageHash)throw new InvalidDataException("Alternate main compatibility validation failed.");
  return true;
 }
 static long Signed(BinaryReader input){
  ulong value=input.ReadUInt64();long magnitude=(long)(value&0x7ffffffffffffffful);
  return (value>>63)!=0?-magnitude:magnitude;
 }
 static void NormalizeJapanese(byte[] image){
  NormalizeRegional(image,"deb92c4cab54dd7df22378ad9ec6212b4a858c75ec5d6fa7d8fe9657f5a604a9","MainJapanese","Japanese");
 }
 static void NormalizeRegional(byte[] image,string inputHash,string resourceName,string region){
  if(image.Length!=MainSize||Hash(image)!=inputHash)
   throw new InvalidDataException(region+" main has an unexpected module image.");
  using var resource=typeof(ModuleCompatibility).Assembly.GetManifestResourceStream("Catherine.AssetSetup.Compatibility."+resourceName)??throw new InvalidDataException(region+" main compatibility data is missing.");
  using var buffer=new MemoryStream();resource.CopyTo(buffer);byte[] bytes=buffer.ToArray();
  using var header=new BinaryReader(new MemoryStream(bytes,false));
  if(!header.ReadBytes(8).AsSpan().SequenceEqual("CATHBSD1"u8)||header.ReadUInt64()!=MainSize)
   throw new InvalidDataException("Japanese compatibility header is invalid.");
  ulong prefix=header.ReadUInt64();var lengths=new ulong[]{header.ReadUInt64(),header.ReadUInt64(),header.ReadUInt64()};
  if(prefix>MainSize||lengths.Any(n=>n>16*1024*1024)||48+lengths[0]+lengths[1]+lengths[2]!=(ulong)bytes.Length)
   throw new InvalidDataException("Japanese compatibility streams are invalid.");
  using var controls=new ZLibStream(new MemoryStream(bytes,48,(int)lengths[0],false),CompressionMode.Decompress);
  using var differences=new ZLibStream(new MemoryStream(bytes,48+(int)lengths[0],(int)lengths[1],false),CompressionMode.Decompress);
  using var extra=new ZLibStream(new MemoryStream(bytes,48+(int)(lengths[0]+lengths[1]),(int)lengths[2],false),CompressionMode.Decompress);
  using var reader=new BinaryReader(controls);byte[] result=new byte[MainSize];long old=0;int position=0,commands=0;
  while((ulong)position<prefix){
   long count=Signed(reader),literal=Signed(reader),seek=Signed(reader);
   if(++commands>MainSize||count<0||literal<0||(ulong)(count+literal)>prefix-(ulong)position)
    throw new InvalidDataException("Japanese compatibility command is outside its image.");
   differences.ReadExactly(result.AsSpan(position,(int)count));
   for(int i=0;i<count;i++){
    long source=checked(old+i);if(source>=0&&source<image.Length)result[position+i]=unchecked((byte)(result[position+i]+image[(int)source]));
   }
   position+=(int)count;old=checked(old+count);
   extra.ReadExactly(result.AsSpan(position,(int)literal));position+=(int)literal;old=checked(old+seek);
  }
  if(controls.ReadByte()!=-1||differences.ReadByte()!=-1||extra.ReadByte()!=-1||Hash(result)!=OutputImageHash)
   throw new InvalidDataException("Japanese main compatibility validation failed.");
  result.CopyTo(image,0);
 }
}
