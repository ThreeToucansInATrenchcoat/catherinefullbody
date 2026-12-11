using System.Security.Cryptography;
namespace Catherine.AssetSetup;

sealed class ExtractedSource : IGameAssetSource
{
    readonly AssetManifest manifest;
    readonly Dictionary<string, string> paths = new(StringComparer.Ordinal);
    readonly Dictionary<string, long> lengths = new(StringComparer.Ordinal);
    readonly Dictionary<string, InputFile> files;
    Dictionary<string, byte[]>? modules;

    internal ExtractedSource(AssetManifest manifest, string folder, Action<ProgressState> progress, CancellationToken cancel)
    {
        this.manifest = manifest;
        files = manifest.Files.ToDictionary(f => f.Path, StringComparer.Ordinal);
        var names = new Dictionary<string, List<string>>(StringComparer.OrdinalIgnoreCase);
        var pending = new Stack<string>(); pending.Push(SourceDiscovery.Normalize(folder));
        while (pending.Count != 0)
        {
            cancel.ThrowIfCancellationRequested(); string directory = pending.Pop();
            progress(new("Indexing game files", directory, 0));
            foreach (string path in Directory.EnumerateFileSystemEntries(directory))
            {
                cancel.ThrowIfCancellationRequested(); var attributes = File.GetAttributes(path);
                if ((attributes & FileAttributes.ReparsePoint) != 0) continue;
                if ((attributes & FileAttributes.Directory) != 0) { pending.Push(path); continue; }
                string name = Path.GetFileName(path);
                if (!names.TryGetValue(name, out var list)) names[name] = list = new();
                list.Add(path);
            }
        }
        foreach (var file in manifest.Files)
        {
            cancel.ThrowIfCancellationRequested();
            string exact = AssetManifest.Resolve(folder, file.Path);
            if (File.Exists(exact) && (File.GetAttributes(exact) & FileAttributes.ReparsePoint) == 0) { paths.Add(file.Path, exact); continue; }
            var matches = names.GetValueOrDefault(Path.GetFileName(file.Path), new())
                .Where(p => file.AcceptsSize(new FileInfo(p).Length)).ToArray();
            if (matches.Length != 1) throw new IOException(file.Path + (matches.Length == 0 ? " — Missing or wrong size." : " — Several matching files were found; select one extracted set."));
            paths.Add(file.Path, matches[0]);
        }
    }

    public Stream OpenFile(string path)
    {
        if (!files.TryGetValue(path, out var file) || !paths.TryGetValue(path, out var source)) throw new IOException(path + " — Missing.");
        FileStream stream;
        try { stream = new FileStream(source, FileMode.Open, FileAccess.Read, FileShare.Read, 262144, FileOptions.SequentialScan); }
        catch (Exception error) when (error is IOException or UnauthorizedAccessException) { throw new IOException(path + " — Cannot read file: " + error.Message, error); }
        if (!file.AcceptsSize(stream.Length) || lengths.TryGetValue(path, out long expected) && stream.Length != expected)
        { stream.Dispose(); throw new IOException(path + " — Wrong size or changed during installation."); }
        return stream;
    }

    public IReadOnlyDictionary<string, long> InputLengths(CancellationToken cancel)
    {
        foreach (var file in manifest.Files)
        {
            cancel.ThrowIfCancellationRequested();
            if (lengths.ContainsKey(file.Path)) continue;
            long size = new FileInfo(paths[file.Path]).Length;
            if (!file.AcceptsSize(size)) throw new IOException(file.Path + " — Wrong size.");
            lengths.Add(file.Path, size);
        }
        return lengths;
    }

    public IReadOnlyDictionary<string, byte[]> ReadModules(CancellationToken cancel)
    {
        if (modules != null) return modules;
        var loaded = new Dictionary<string, byte[]>(StringComparer.Ordinal);
        foreach (var file in manifest.Files.Where(f => f.Path.StartsWith("exefs/", StringComparison.Ordinal)))
        {
            cancel.ThrowIfCancellationRequested(); using var stream = OpenFile(file.Path);
            if (stream.Length > 32 * 1024 * 1024) throw new IOException(file.Path + " — Game module is too large.");
            byte[] bytes = new byte[(int)stream.Length]; stream.ReadExactly(bytes);
            if (!file.Accepts(bytes.Length, Convert.ToHexString(SHA256.HashData(bytes)))) throw new IOException(file.Path + " — Checksum mismatch.");
            loaded.Add(file.Path, bytes);
        }
        modules = loaded; return modules;
    }
}
