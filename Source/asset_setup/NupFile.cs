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
        byte[] contents = new byte[checked((int)Long(header, 0x10))];
        file.Position = Long(header, 0x08);
        file.ReadExactly(contents);
        if (!SHA256.HashData(contents).AsSpan().SequenceEqual(header.AsSpan(0x18, 32))) throw new InvalidDataException();

        int packageCount = Int(contents, 0x04), directoryCount = (int)Long(contents, 0x08), fileCount = (int)Long(contents, 0x10);
        int directories = 0x30 + packageCount * PackageSize, files = directories + directoryCount * DirectorySize;
        int children = files + fileCount * FileSize, names = (int)Long(contents, 0x18);
        string Name(int record) => Encoding.UTF8.GetString(contents, names + Int(contents, record), Int(contents, record + 4));

        for (int i = 0; i < packageCount; i++)
        {
            int package = 0x30 + i * PackageSize;
            var found = new Dictionary<string, Entry>(StringComparer.Ordinal);
            void AddFolder(uint folder, string path)
            {
                if (folder == NoDirectory) return;
                int directory = directories + (int)folder * DirectorySize, first = Int(contents, directory + 8), count = Int(contents, directory + 12);
                for (int child = first; child < first + count; child++)
                {
                    int id = Int(contents, children + child * 4);
                    if (id < directoryCount) { AddFolder((uint)id, path + Name(directories + id * DirectorySize) + "/"); continue; }
                    int entry = files + (id - directoryCount) * FileSize;
                    byte codec = contents[entry + 0x40];
                    if (codec > 1) throw new IOException("This .nup file uses an unsupported compression.");
                    found[path + Name(entry)] = new(Long(contents, entry + 0x10), Long(contents, entry + 0x18), Long(contents, entry + 0x08),
                        Convert.ToHexString(contents, entry + 0x20, 32), codec == 1);
                }
            }
            AddFolder((uint)Int(contents, package + 0x0C), "exefs/");
            AddFolder((uint)Int(contents, package + 0x10), "romfs/");
            Packages.Add(new(contents[package + 0x18], (uint)Int(contents, package + 0x14), found));
        }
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
