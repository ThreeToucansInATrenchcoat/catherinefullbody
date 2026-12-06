using System.Buffers.Binary;
namespace Catherine.AssetSetup;

// IPS is user-supplied translation data. Only initialized non-code segments may
// change; no original or patched NSO is written. Apply before reading RELA so
// translated string pointers are relocated along with the rest of the module.
static class NsoTranslation {
 public static void Apply(ReadOnlySpan<byte> raw, byte[] image, byte[] patch) {
  if(patch.Length<8||patch.Length>1024*1024||!patch.AsSpan(0,5).SequenceEqual("PATCH"u8))throw new InvalidDataException("Invalid translation IPS header.");
  var edits=new List<(int Offset,byte[] Data)>();int at=5;
  while(true){
   if(at>patch.Length-3)throw new InvalidDataException("Truncated translation IPS.");
   if(patch.AsSpan(at,3).SequenceEqual("EOF"u8)){at+=3;break;}
   if(at>patch.Length-5)throw new InvalidDataException("Truncated translation IPS record.");
   int offset=(patch[at]<<16|patch[at+1]<<8|patch[at+2])-0x100;
   int count=patch[at+3]<<8|patch[at+4];at+=5;byte[] bytes;
   if(count==0){
    if(at>patch.Length-3)throw new InvalidDataException("Truncated translation IPS run.");
    count=patch[at]<<8|patch[at+1];bytes=new byte[count];Array.Fill(bytes,patch[at+2]);at+=3;
   }else{
    if(at>patch.Length-count)throw new InvalidDataException("Truncated translation IPS payload.");
    bytes=patch.AsSpan(at,count).ToArray();at+=count;
   }
   bool valid=false;
   for(int i=1;i<3;i++){
    uint start=BinaryPrimitives.ReadUInt32LittleEndian(raw.Slice(0x14+16*i,4));
    uint size=BinaryPrimitives.ReadUInt32LittleEndian(raw.Slice(0x18+16*i,4));
    if(offset>=0&&(ulong)offset>=start&&(ulong)offset+(uint)count<=(ulong)start+size)valid=true;
   }
   if(count==0||!valid||offset>image.Length-count)throw new InvalidDataException("Translation IPS touches code or unmapped memory.");
   edits.Add((offset,bytes));
  }
  if(at!=patch.Length)throw new InvalidDataException("Unsupported translation IPS trailer.");
  foreach(var edit in edits)edit.Data.CopyTo(image,edit.Offset);
 }
}
