using System.Buffers.Binary;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;

namespace Catherine.AssetSetup;

// A .nup holds the unpacked, unencrypted files of a base game and its updates.
// Format: https://github.com/a55uka/nup/blob/main/SPEC.md
sealed class NupFile
{
    internal const byte Base = 0, Update = 1;
    const uint NoDirectory = 0xFFFFFFFF;
    const int PackageSize = 0x40, DirectorySize = 0x18, FileSize = 0x50;
    internal sealed record Entry(long Offset, long Packed, long Size, string Sha256, bool Compressed);
    internal sealed record Package(byte Kind, uint Version, Dictionary<string, Entry> Files);
    readonly string filename;
    public List<Package> Packages { get; } = new();

    public static bool Is(string path) => Path.GetExtension(path).Equals(".nup", StringComparison.OrdinalIgnoreCase);

    public NupFile(string filename)
    {
        this.filename = filename;
        try { ReadContents(); }
        catch (Exception e) when (e is EndOfStreamException or not (IOException or UnauthorizedAccessException))
        {
            throw new IOException("This .nup file is damaged or incomplete.");
        }
    }

    void ReadContents()
    {
        using var file = File.OpenRead(filename);
        byte[] header = new byte[0x80];
        file.ReadExactly(header);
        if (!header.AsSpan(0, 4).SequenceEqual("NUP\u0001"u8)) throw new IOException("This is not a supported .nup file.");
        long toc = Long(header, 8), size = Long(header, 0x10), blob = Long(header, 0x38);
        // Bound allocations before trusting the table, even for a large or sparse file.
        Require(toc >= header.Length && toc == BinaryPrimitives.ReadUInt16LittleEndian(header.AsSpan(4)) &&
            BinaryPrimitives.ReadUInt16LittleEndian(header.AsSpan(6)) >= 1 && Int(header, 0x4C) == 0 &&
            size is >= 0x30 and <= 64 * 1024 * 1024 && blob >= toc + size && blob % 16 == 0 &&
            blob <= file.Length && Long(header, 0x40) == file.Length);
        byte[] contents = new byte[(int)size];
        file.Position = toc;
        file.ReadExactly(contents);
        Require(SHA256.HashData(contents).AsSpan().SequenceEqual(header.AsSpan(0x18, 32)) &&
            contents.AsSpan(0, 4).SequenceEqual("TOC\u0001"u8));

        int packages = Int(contents, 4);
        int dirs = checked((int)Long(contents, 8)), files = checked((int)Long(contents, 0x10));
        Require(packages > 0 && packages == Int(header, 0x48) && dirs >= packages && files >= 0);
        int dirStart = checked(0x30 + packages * PackageSize);
        int fileStart = checked(dirStart + dirs * DirectorySize);
        int children = checked(fileStart + files * FileSize);
        int names = checked((int)Long(contents, 0x18)), pool = checked((int)Long(contents, 0x20));
        Require(names >= children && (names - children) % 4 == 0 && pool >= 0 && pool <= contents.Length - names);
        int slots = (names - children) / 4;
        var utf8 = new UTF8Encoding(false, true);
        string Name(int record)
        {
            int offset = Int(contents, record), length = Int(contents, record + 4);
            Require(offset >= 0 && length is > 0 and <= 4096 && offset <= pool - length);
            string name = utf8.GetString(contents, names + offset, length);
            Require(name is not ("." or "..") && !name.Contains('/') && !name.Contains('\\') && !name.Contains('\0'));
            return name;
        }

        // A node belongs to one tree. Deduplicated file contents share extents, not node IDs.
        var visited = new bool[dirs + files];
        long pathBudget = 64 * 1024 * 1024;
        for (int i = 0; i < packages; i++)
        {
            int package = 0x30 + i * PackageSize;
            Require(contents[package + 0x18] <= 4 && (uint)Int(contents, package + 8) < dirs);
            var found = new Dictionary<string, Entry>(StringComparer.Ordinal);
            void AddFolder(uint folder, string path, int depth = 0)
            {
                if (folder == NoDirectory) return;
                Require(folder < dirs && depth < 128 && !visited[folder]);
                visited[folder] = true;
                int directory = dirStart + (int)folder * DirectorySize;
                int first = Int(contents, directory + 8), count = Int(contents, directory + 12);
                Require(first >= 0 && count >= 0 && first <= slots - count);
                for (int child = first; child < first + count; child++)
                {
                    int id = Int(contents, children + child * 4);
                    Require(id >= 0 && id < visited.Length && !visited[id]);
                    int entry = id < dirs ? dirStart + id * DirectorySize : fileStart + (id - dirs) * FileSize;
                    string full = path + Name(entry);
                    pathBudget -= full.Length;
                    Require(full.Length <= 4096 && pathBudget >= 0);
                    if (id < dirs) { AddFolder((uint)id, full + "/", depth + 1); continue; }
                    visited[id] = true;
                    byte codec = contents[entry + 0x40];
                    if (codec > 1) throw new IOException("This .nup file uses an unsupported compression.");
                    long offset = Long(contents, entry + 0x10), packed = Long(contents, entry + 0x18), length = Long(contents, entry + 8);
                    Require(length == 0 ? offset == 0 && packed == 0 && codec == 0 :
                        length > 0 && packed > 0 && offset >= blob && offset % 16 == 0 &&
                        offset <= file.Length - packed && (codec != 0 || packed == length));
                    found.Add(full, new(offset, packed, length, Convert.ToHexString(contents, entry + 0x20, 32), codec == 1));
                }
            }
            AddFolder((uint)Int(contents, package + 0x0C), "exefs/");
            AddFolder((uint)Int(contents, package + 0x10), "romfs/");
            Packages.Add(new(contents[package + 0x18], (uint)Int(contents, package + 0x14), found));
        }
    }

    static void Require(bool valid)
    {
        if (!valid) throw new InvalidDataException();
    }

    static int Int(byte[] data, int offset) => BinaryPrimitives.ReadInt32LittleEndian(data.AsSpan(offset));
    static long Long(byte[] data, int offset) => BinaryPrimitives.ReadInt64LittleEndian(data.AsSpan(offset));

    public Stream Open(Entry entry) => new EntryStream(filename, entry);

    // Forward-only: the package writer reads every file once, from start to end.
    sealed class EntryStream : Stream
    {
        readonly FileStream file;
        readonly long length;
        readonly byte[] packed = Array.Empty<byte>(), unpacked = Array.Empty<byte>();
        long position, remaining;
        int used;
        nint decoder;
        Zstd.Buffer input, output;

        public EntryStream(string filename, Entry entry)
        {
            length = entry.Size;
            remaining = entry.Packed;
            file = File.OpenRead(filename);
            file.Position = entry.Offset;
            if (!entry.Compressed) return;
            packed = GC.AllocateUninitializedArray<byte>(128 * 1024, pinned: true);
            unpacked = GC.AllocateUninitializedArray<byte>(128 * 1024, pinned: true);
            input.Data = Marshal.UnsafeAddrOfPinnedArrayElement(packed, 0);
            output.Data = Marshal.UnsafeAddrOfPinnedArrayElement(unpacked, 0);
            output.Size = (nuint)unpacked.Length;
            decoder = Zstd.ZSTD_createDStream();
            if (decoder == 0) { file.Dispose(); throw new IOException("Could not initialize Zstandard."); }
        }

        public override int Read(Span<byte> target)
        {
            int count = (int)Math.Min(target.Length, length - position);
            if (count == 0) return 0;
            if (decoder == 0) count = file.Read(target[..count]);
            else
            {
                if (used == (int)output.Position) Unpack();
                count = Math.Min(count, (int)output.Position - used);
                unpacked.AsSpan(used, count).CopyTo(target);
                used += count;
            }
            if (count == 0) throw Damaged();
            position += count;
            return count;
        }

        void Unpack()
        {
            used = 0;
            output.Position = 0;
            while (output.Position == 0)
            {
                if (input.Position == input.Size && remaining > 0)
                {
                    int count = file.Read(packed, 0, (int)Math.Min(packed.Length, remaining));
                    if (count == 0) throw Damaged();
                    remaining -= count;
                    input.Size = (nuint)count;
                    input.Position = 0;
                }
                bool last = input.Position == input.Size;
                if (Zstd.ZSTD_isError(Zstd.ZSTD_decompressStream(decoder, ref output, ref input)) != 0 || last && output.Position == 0) throw Damaged();
            }
        }

        static IOException Damaged() => new("This .nup file is damaged or incomplete.");
        public override int Read(byte[] buffer, int offset, int count) => Read(buffer.AsSpan(offset, count));
        public override long Length => length;
        public override long Position { get => position; set => throw new NotSupportedException(); }
        public override bool CanRead => true;
        public override bool CanSeek => false;
        public override bool CanWrite => false;
        public override void Flush() { }
        public override long Seek(long offset, SeekOrigin origin) => throw new NotSupportedException();
        public override void SetLength(long value) => throw new NotSupportedException();
        public override void Write(byte[] buffer, int offset, int count) => throw new NotSupportedException();
        protected override void Dispose(bool disposing)
        {
            if (decoder != 0) Zstd.ZSTD_freeDStream(decoder);
            decoder = 0;
            if (disposing) file.Dispose();
            base.Dispose(disposing);
        }
    }

    // The game's own Zstandard decoder (Source/imports/base/third_party/zstd): part of
    // Catherine.exe on Windows, a small library inside the setup tool on Linux.
    static class Zstd
    {
#if CATHERINE_NATIVE_SETUP
        const string Library = "__Internal";
#else
        const string Library = "catherine_zstd";
#endif
        // ZSTD_inBuffer and ZSTD_outBuffer share this layout.
        internal struct Buffer { public nint Data; public nuint Size, Position; }
        [DllImport(Library)] internal static extern nint ZSTD_createDStream();
        [DllImport(Library)] internal static extern nuint ZSTD_freeDStream(nint stream);
        [DllImport(Library)] internal static extern nuint ZSTD_decompressStream(nint stream, ref Buffer output, ref Buffer input);
        [DllImport(Library)] internal static extern uint ZSTD_isError(nuint code);
    }
}
