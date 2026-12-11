using System.Buffers.Binary;

namespace Catherine.AssetSetup;

static class RomfsLayout
{
    // Keep the reserved offsets stable, but report the actual size of a smaller
    // base-game file. In particular, Western 1.0's mov429 is shorter than 1.01's.
    public static IEnumerable<MetadataSegment> ForInputs(AssetManifest manifest,IReadOnlyDictionary<string,string> inputs)
        =>ForSizes(manifest,inputs.ToDictionary(p=>p.Key,p=>new FileInfo(p.Value).Length));

    public static IEnumerable<MetadataSegment> ForSizes(AssetManifest manifest,IReadOnlyDictionary<string,long> inputs)
    {
        var shorter=manifest.Files.Where(f=>f.RomfsOffset>=0&&inputs.ContainsKey(f.Path))
            .Select(f=>(File:f,Size:inputs[f.Path])).Where(v=>v.Size!=v.File.PackageSize).ToArray();
        if(shorter.Length==0)return manifest.RomfsMetadata;
        byte[] header=Convert.FromBase64String(manifest.RomfsMetadata.Single(m=>m.Offset==0).Data);
        if(header.Length<80)throw new InvalidDataException("Incomplete RomFS header.");
        long table=checked((long)BinaryPrimitives.ReadUInt64LittleEndian(header.AsSpan(56)));
        long tableSize=checked((long)BinaryPrimitives.ReadUInt64LittleEndian(header.AsSpan(64)));
        long data=checked((long)BinaryPrimitives.ReadUInt64LittleEndian(header.AsSpan(72)));
        var segments=manifest.RomfsMetadata.Select(m=>new MetadataSegment{Offset=m.Offset,Data=m.Data}).ToArray();
        var segment=segments.Single(m=>m.Offset<=table&&Convert.FromBase64String(m.Data).LongLength>=table-m.Offset+tableSize);
        byte[] bytes=Convert.FromBase64String(segment.Data);
        int start=checked((int)(table-segment.Offset)),end=checked(start+(int)tableSize);
        var replacements=shorter.ToDictionary(v=>v.File.RomfsOffset-data,v=>v.Size);
        for(int at=start;at<end;)
        {
            if(at>end-32)throw new InvalidDataException("Invalid RomFS file table.");
            long offset=checked((long)BinaryPrimitives.ReadUInt64LittleEndian(bytes.AsSpan(at+8)));
            if(replacements.Remove(offset,out long size))BinaryPrimitives.WriteUInt64LittleEndian(bytes.AsSpan(at+16),(ulong)size);
            int name=checked((int)BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(at+28)));
            at=checked(at+32+((name+3)&~3));
        }
        if(replacements.Count!=0)throw new InvalidDataException("A variant input is missing from the RomFS table.");
        segment.Data=Convert.ToBase64String(bytes);return segments;
    }
}
