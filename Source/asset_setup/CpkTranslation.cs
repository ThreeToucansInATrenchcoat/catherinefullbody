using System.Buffers.Binary;
using System.Security.Cryptography;
using System.Text;

namespace Catherine.AssetSetup;

// Append independently named Russian resources while preserving every original
// entry, ID and payload position. Only generated working files are written.
static class CpkTranslation {
 sealed record Column(string Name,int Kind);
 sealed record Table(byte[] Magic,uint Flags,string Name,List<Column> Columns,List<Dictionary<string,object?>> Rows);
 static int Width(int kind)=>kind switch{0 or 1=>1,2 or 3=>2,4 or 5 or 8 or 10=>4,6 or 7 or 9 or 11=>8,_=>throw new InvalidDataException("Invalid UTF type.")};
 static ulong U(object? value)=>Convert.ToUInt64(value);
 static uint B32(byte[] b,int at)=>BinaryPrimitives.ReadUInt32BigEndian(b.AsSpan(at,4));
 static ulong B64(byte[] b,int at)=>BinaryPrimitives.ReadUInt64BigEndian(b.AsSpan(at,8));
 static string Name(Dictionary<string,object?> row)=>string.Join('/',new[]{(string?)row["DirName"],(string?)row["FileName"]}.Where(v=>!string.IsNullOrEmpty(v)));
 static Table Read(Stream stream,long offset){
  stream.Position=offset;byte[] header=new byte[16];stream.ReadExactly(header);
  long size=checked((long)BinaryPrimitives.ReadUInt64LittleEndian(header.AsSpan(8)));if(size<32||size>16*1024*1024)throw new InvalidDataException("Invalid CPK table size.");
  byte[] raw=new byte[(int)size];stream.ReadExactly(raw);
  if(!raw.AsSpan(0,4).SequenceEqual("@UTF"u8)){uint key=0x655f;for(int i=0;i<raw.Length;i++){raw[i]^=(byte)key;key=unchecked(key*0x4115)&65535;}}
  if(!raw.AsSpan(0,4).SequenceEqual("@UTF"u8))throw new InvalidDataException("Invalid CPK table.");
  int rows=checked((int)B32(raw,8)+8),strings=checked((int)B32(raw,12)+8),binary=checked((int)B32(raw,16)+8),count=checked((int)B32(raw,28));
  int columns=BinaryPrimitives.ReadUInt16BigEndian(raw.AsSpan(24,2)),width=BinaryPrimitives.ReadUInt16BigEndian(raw.AsSpan(26,2));
  if(count<0||count>100000||columns>256)throw new InvalidDataException("Oversized CPK table.");
  string Text(uint at){int start=checked(strings+(int)at),end=Array.IndexOf(raw,(byte)0,start);if(end<start)throw new InvalidDataException("Invalid CPK string.");return Encoding.UTF8.GetString(raw,start,end-start);}
  object Value(int kind,ref int at){
   object result=kind switch{0=>(ulong)raw[at],1=>(long)(sbyte)raw[at],2=>(ulong)BinaryPrimitives.ReadUInt16BigEndian(raw.AsSpan(at,2)),3=>(long)BinaryPrimitives.ReadInt16BigEndian(raw.AsSpan(at,2)),4=>(ulong)B32(raw,at),5=>(long)unchecked((int)B32(raw,at)),6=>B64(raw,at),7=>unchecked((long)B64(raw,at)),8=>BitConverter.Int32BitsToSingle(unchecked((int)B32(raw,at))),9=>BitConverter.Int64BitsToDouble(unchecked((long)B64(raw,at))),10=>Text(B32(raw,at)),11=>raw.AsSpan(checked(binary+(int)B32(raw,at)),checked((int)B32(raw,at+4))).ToArray(),_=>throw new InvalidDataException("Invalid CPK value.")};
   at+=Width(kind);return result;
  }
  var specs=new List<(Column Column,int Storage,object? Constant)>();int position=32;
  for(int i=0;i<columns;i++){int tag=raw[position++];var column=new Column(Text(B32(raw,position)),tag&15);position+=4;object? constant=null;if((tag&0xf0)==0x30)constant=Value(column.Kind,ref position);specs.Add((column,tag&0xf0,constant));}
  var data=new List<Dictionary<string,object?>>();
  for(int i=0;i<count;i++){position=checked(rows+i*width);var row=new Dictionary<string,object?>();foreach(var spec in specs)row.Add(spec.Column.Name,spec.Storage==0x50?Value(spec.Column.Kind,ref position):spec.Constant);data.Add(row);}
  return new(header[..4],BinaryPrimitives.ReadUInt32LittleEndian(header.AsSpan(4)),Text(B32(raw,20)),specs.Select(v=>v.Column).ToList(),data);
 }
 static byte[] Write(Table table){
  using var strings=new MemoryStream();using var binary=new MemoryStream();var names=new Dictionary<string,uint>();
  uint Text(string name){if(!names.TryGetValue(name,out uint at)){at=checked((uint)strings.Length);names[name]=at;strings.Write(Encoding.UTF8.GetBytes(name));strings.WriteByte(0);}return at;}
  uint tableName=Text(table.Name);
  byte[] Big(ulong value,int bytes){byte[] output=new byte[bytes];for(int i=0;i<bytes;i++)output[bytes-1-i]=(byte)(value>>(8*i));return output;}
  byte[] Value(int kind,object? value){
   if(kind==10)return Big(Text((string)value!),4);
   if(kind==11){byte[] data=(byte[])value!;uint at=checked((uint)binary.Length);binary.Write(data);return Big(at,4).Concat(Big(checked((uint)data.Length),4)).ToArray();}
   ulong number=kind switch{1 or 3 or 5 or 7=>unchecked((ulong)Convert.ToInt64(value)),8=>unchecked((uint)BitConverter.SingleToInt32Bits(Convert.ToSingle(value))),9=>unchecked((ulong)BitConverter.DoubleToInt64Bits(Convert.ToDouble(value))),_=>U(value)};return Big(number,Width(kind));
  }
  using var columns=new MemoryStream();var variable=new List<Column>();int width=0;
  foreach(var column in table.Columns){
   var values=table.Rows.Select(r=>r[column.Name]).ToList();int storage=values.All(v=>v is null)?0x10:values.All(v=>Equals(v,values[0]))?0x30:0x50;
   columns.WriteByte((byte)(storage|column.Kind));columns.Write(Big(Text(column.Name),4));
   if(storage==0x30)columns.Write(Value(column.Kind,values[0]));else if(storage==0x50){variable.Add(column);width+=Width(column.Kind);}
  }
  using var rows=new MemoryStream();foreach(var row in table.Rows)foreach(var column in variable)rows.Write(Value(column.Kind,row[column.Name]));
  uint rowOffset=checked(32u+(uint)columns.Length),stringOffset=checked(rowOffset+(uint)rows.Length),binaryOffset=checked(stringOffset+(uint)strings.Length);
  using var raw=new MemoryStream();raw.Write("@UTF"u8);raw.Write(Big(binaryOffset+(uint)binary.Length-8,4));raw.Write(Big(rowOffset-8,4));raw.Write(Big(stringOffset-8,4));raw.Write(Big(binaryOffset-8,4));raw.Write(Big(tableName,4));raw.Write(Big((uint)table.Columns.Count,2));raw.Write(Big((uint)width,2));raw.Write(Big((uint)table.Rows.Count,4));
  columns.Position=rows.Position=strings.Position=binary.Position=0;columns.CopyTo(raw);rows.CopyTo(raw);strings.CopyTo(raw);binary.CopyTo(raw);
  byte[] bytes=raw.ToArray();uint key=0x655f;for(int i=0;i<bytes.Length;i++){bytes[i]^=(byte)key;key=unchecked(key*0x4115)&65535;}
  using var output=new MemoryStream();output.Write(table.Magic);using(var writer=new BinaryWriter(output,Encoding.UTF8,true)){writer.Write(table.Flags);writer.Write((ulong)bytes.Length);writer.Write(bytes);}return output.ToArray();
 }
 static void RepairApk(byte[] data){
  if(data.Length<16)return;uint count=BinaryPrimitives.ReadUInt32LittleEndian(data.AsSpan(4));if(count==0||count>=8192||16+176L*count>data.Length)return;
  var offsets=new int[(int)count];for(int i=0;i<count;i++){uint at=BinaryPrimitives.ReadUInt32LittleEndian(data.AsSpan(16+176*i+152));if(at<16+176L*count||at>data.Length)return;offsets[i]=(int)at;}
  for(int i=0;i<count;i++){
   int offset=offsets[i];if(offset>data.Length-32||!data.AsSpan(offset,4).SequenceEqual("ZZZ1"u8))continue;
   uint chunks=BinaryPrimitives.ReadUInt32LittleEndian(data.AsSpan(offset+16));long baseOffset=32+16L*chunks;if(chunks==0||chunks>1024||offset+baseOffset>data.Length)continue;
   long needed=0;for(int j=0;j<chunks;j++)needed=Math.Max(needed,baseOffset+BinaryPrimitives.ReadUInt32LittleEndian(data.AsSpan(offset+32+16*j))+BinaryPrimitives.ReadUInt32LittleEndian(data.AsSpan(offset+36+16*j)));
   int end=offsets.Where(v=>v>offset).DefaultIfEmpty(data.Length).Min();uint stored=BinaryPrimitives.ReadUInt32LittleEndian(data.AsSpan(16+176*i+128));
   if(stored<needed&&needed<=end-offset)BinaryPrimitives.WriteUInt32LittleEndian(data.AsSpan(16+176*i+128),checked((uint)needed));
  }
 }
 public static string Prepare(InputFile input,IReadOnlyDictionary<string,string> locations,string root,CancellationToken cancel){
  string target=Path.Combine(root,"assets-setup-work","Russian",Path.GetFileName(input.Path));Directory.CreateDirectory(Path.GetDirectoryName(target)!);
  bool Valid(string path){if(!File.Exists(path)||new FileInfo(path).Length!=input.PreparedSize)return false;using var file=File.OpenRead(path);return Convert.ToHexString(SHA256.HashData(file)).Equals(input.PreparedSha256,StringComparison.OrdinalIgnoreCase);}
  if(Valid(target))return target;
  string temporary=target+".building";
  try{Merge(locations[input.Path],locations[input.Translation],temporary,cancel);if(!Valid(temporary))throw new InvalidDataException("Merged Russian archive does not match its recipe: "+input.Path);File.Move(temporary,target,true);return target;}finally{File.Delete(temporary);}
 }
 public static void Merge(string original,string translation,string target,CancellationToken cancel){
  using var source=File.OpenRead(original);using var patch=File.OpenRead(translation);
  var header=Read(source,0);var meta=header.Rows.Single();var toc=Read(source,checked((long)U(meta["TocOffset"])));ulong origin=Math.Min(U(meta["TocOffset"]),U(meta["ContentOffset"]));
  var patchHeader=Read(patch,0).Rows.Single();var translated=Read(patch,checked((long)U(patchHeader["TocOffset"])));ulong patchOrigin=Math.Min(U(patchHeader["TocOffset"]),U(patchHeader["ContentOffset"]));
  var originals=toc.Rows.ToDictionary(Name,StringComparer.Ordinal);ulong alignment=U(meta["Align"]),nextId=toc.Rows.Max(r=>U(r["ID"]))+1;
  using var output=new FileStream(target,FileMode.Create,FileAccess.ReadWrite,FileShare.None);source.Position=0;source.CopyTo(output,4*1024*1024);
  long Align(long position)=>checked((position+(long)alignment-1)/(long)alignment*(long)alignment);
  void Pad(long end){byte[] zeros=new byte[2048];while(output.Position<end)output.Write(zeros,0,(int)Math.Min(zeros.Length,end-output.Position));}
  foreach(var row in translated.Rows){
   cancel.ThrowIfCancellationRequested();string name=Name(row);var old=originals[name];int size=checked((int)U(row["FileSize"]));byte[] bytes=new byte[size];patch.Position=checked((long)(patchOrigin+U(row["FileOffset"])));patch.ReadExactly(bytes);
   if(U(row["FileSize"])==U(old["FileSize"])&&U(row["ExtractSize"])==U(old["ExtractSize"])){
    byte[] previous=new byte[size];source.Position=checked((long)(origin+U(old["FileOffset"])));source.ReadExactly(previous);if(previous.AsSpan().SequenceEqual(bytes))continue;
   }
   if(name.EndsWith(".apk",StringComparison.OrdinalIgnoreCase)&&U(row["FileSize"])==U(row["ExtractSize"]))RepairApk(bytes);
   Pad(Align(output.Position));ulong position=checked((ulong)output.Position);output.Write(bytes);
   var extra=new Dictionary<string,object?>(row);extra["DirName"]="russian"+((string?)row["DirName"] is {Length:>0} directory?"/"+directory:"");extra["FileOffset"]=position-origin;extra["ID"]=nextId++;toc.Rows.Add(extra);
  }
  Pad(Align(output.Position));ulong tableOffset=checked((ulong)output.Position);meta["ContentOffset"]=origin;meta["ContentSize"]=tableOffset-origin;meta["TocOffset"]=tableOffset;meta["Files"]=(ulong)toc.Rows.Count;
  // Aliases are appended after the original rows, outside CRI path collation.
  // Let the native binder construct its lookup index rather than binary-search
  // this table under the original Sorted=1 promise.
  meta["Sorted"]=(ulong)0;
  byte[] table=Write(toc);meta["TocSize"]=(ulong)table.Length;output.Write(table);byte[] first=Write(header);if(first.Length>2048)throw new InvalidDataException("CPK header is too large.");output.Position=0;output.Write(first);Pad(2048);
 }
}
