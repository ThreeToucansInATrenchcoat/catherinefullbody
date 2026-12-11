using System.Buffers.Binary;
using System.IO.Compression;
using System.Text;

namespace Catherine.AssetSetup;

// Region probes inspect a few filenames in the RomFS index, not original-file
// hashes or the size of the compressed package. Only small metadata blocks read.
sealed class PackageRegion
{
    readonly ZipArchive zip;
    readonly Dictionary<int,byte[]> blocks=new();
    readonly byte[] directories,files;
    readonly long romfsSize;
    public PackageRegion(ZipArchive zip,long romfsSize)
    {
        this.zip=zip;this.romfsSize=romfsSize;
        byte[] header=Read(0,80);
        if(U64(header,0)!=80)throw new InvalidDataException("Invalid RomFS header.");
        directories=Read(U64(header,24),CheckedSize(U64(header,32)));
        files=Read(U64(header,56),CheckedSize(U64(header,64)));
    }
    static int CheckedSize(long size)=>size is >=0 and <=64*1024*1024 ? (int)size : throw new InvalidDataException("Invalid RomFS index size.");
    static long U64(byte[] bytes,int at)=>checked((long)BinaryPrimitives.ReadUInt64LittleEndian(bytes.AsSpan(at,8)));
    static uint U32(byte[] bytes,int at)=>BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(at,4));
    byte[] Read(long offset,int size)
    {
        if(offset<0||offset>romfsSize||size>romfsSize-offset)throw new InvalidDataException("RomFS index is outside the package.");
        byte[] result=new byte[size];int written=0;
        while(written<size)
        {
            int index=checked((int)(offset/262144));
            if(!blocks.TryGetValue(index,out var block))
            {
                var entry=zip.GetEntry($"romfs/blocks/{index:D6}.bin")??throw new InvalidDataException("Missing RomFS index block.");
                if(entry.Length!=Math.Min(262144,romfsSize-(long)index*262144))throw new InvalidDataException("Invalid RomFS block length.");
                block=new byte[(int)entry.Length];using var input=entry.Open();input.ReadExactly(block);
                if(Crc.Compute(block)!=entry.Crc32)throw new InvalidDataException("Corrupt RomFS index block.");
                blocks.Add(index,block);
            }
            int within=(int)(offset%262144),take=Math.Min(size-written,block.Length-within);
            block.AsSpan(within,take).CopyTo(result.AsSpan(written));offset+=take;written+=take;
        }
        return result;
    }
    bool Contains(string path)
    {
        string[] parts=path.Split('/');int directory=0;
        for(int part=0;part<parts.Length;part++)
        {
            bool file=part==parts.Length-1;byte[] table=file?files:directories;int header=file?32:24;
            uint entry=U32(directories,directory+(file?12:8));bool found=false;int visited=0;
            while(entry!=uint.MaxValue)
            {
                if(++visited>table.Length/4+1||entry>table.Length-header)throw new InvalidDataException("Invalid RomFS directory link.");
                int at=(int)entry,length=checked((int)U32(table,at+header-4));
                if(length<0||length>table.Length-at-header)throw new InvalidDataException("Invalid RomFS filename.");
                if(Encoding.UTF8.GetString(table,at+header,length)==parts[part]){if(file)return true;directory=at;found=true;break;}
                entry=U32(table,at+4);
            }
            if(!found)return false;
        }
        return false;
    }
    public string Detect()
    {
        bool western=Contains("data/sound_JP/catherineFB.acf");
        bool japanese=Contains("data/system/font/font0.fnt")&&Contains("data/system/image/overlay.png");
        bool asian=Contains("data/movie/C_mov021.usm")&&Contains("data/movie/K_mov021.usm");
        if((western?1:0)+(japanese?1:0)+(asian?1:0)!=1)throw new InvalidDataException("The package's region could not be identified from its game files.");
        return western?"western":japanese?"ja":"asian";
    }
}
