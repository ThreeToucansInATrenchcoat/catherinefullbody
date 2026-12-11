using System.Security.Cryptography;

namespace Catherine.AssetSetup;

sealed record SourceCandidate(string Folder, string Profile, string Locale = "")
{
    public override string ToString() => $"{Folder}  ({Profile})";
}
sealed record SourceSearchResult(List<SourceCandidate> Candidates, List<string> Problems);

// Discovery never contributes files to the installer. Each root is checked on
// its own; only the user's chosen root is subsequently scanned for installation.
static class SourceDiscovery
{
    static StringComparer Paths => OperatingSystem.IsWindows() ? StringComparer.OrdinalIgnoreCase : StringComparer.Ordinal;
    static bool IsPart(string name) => name.Equals("romfs", StringComparison.OrdinalIgnoreCase) || name.Equals("exefs", StringComparison.OrdinalIgnoreCase);

    public static string Normalize(string folder)
    {
        var selected = new DirectoryInfo(Path.GetFullPath(folder));
        for (var at = selected; at != null; at = at.Parent)
            if (IsPart(at.Name) && at.Parent != null) return at.Parent.FullName;
        return selected.FullName;
    }

    static string[] Entries(string folder, List<string>? errors = null)
    {
        try { return Directory.GetFileSystemEntries(folder).Order(Paths).ToArray(); }
        catch (Exception e) when (e is IOException or UnauthorizedAccessException)
        {
            errors?.Add($"Cannot read {folder}: {e.Message}");
            return Array.Empty<string>();
        }
    }

    static FileAttributes? Attributes(string path)
    {
        try { return File.GetAttributes(path); }
        catch (Exception e) when (e is IOException or UnauthorizedAccessException) { return null; }
    }

    public static List<string> FindRoots(string selected, Action<ProgressState> report, CancellationToken cancel)
    {
        string root = Normalize(selected);
        // A selected member of a set is unambiguous, including incomplete sets.
        if (!Paths.Equals(root, Path.TrimEndingDirectorySeparator(Path.GetFullPath(selected)))) return new() { root };
        var roots = new List<string>();
        var pending = new Queue<string>(); pending.Enqueue(root);
        while (pending.Count != 0)
        {
            cancel.ThrowIfCancellationRequested();
            string directory = pending.Dequeue();
            report(new("Looking for game folders", directory, 0));
            var children = Entries(directory).Where(p => Attributes(p) is { } a &&
                (a & (FileAttributes.Directory | FileAttributes.ReparsePoint)) == FileAttributes.Directory).ToArray();
            if (children.Any(p => IsPart(Path.GetFileName(p))))
            {
                roots.Add(directory);
                // Do not rediscover subdirectories of this same set.
                continue;
            }
            foreach (string child in children) pending.Enqueue(child);
        }
        return roots;
    }

    public static SourceSearchResult CheckCandidates(string root, IReadOnlyList<string> folders,
        Action<ProgressState> report, CancellationToken cancel, bool verifyContents = true)
    {
        var manifests = AssetProfiles.Manifests.Where(n => n != AssetProfiles.Manifest("ru")).Select(n => Path.Combine(root, n)).Where(File.Exists)
            .Select(AssetManifest.Load).OrderByDescending(m => m.Locale == "ru").ToArray();
        var result = new List<SourceCandidate>();
        var problems = new List<string>();
        foreach (string folder in folders)
        {
            cancel.ThrowIfCancellationRequested();
            var files = new Dictionary<string, List<string>>(StringComparer.OrdinalIgnoreCase);
            var pending = new Stack<string>(); pending.Push(folder);
            while (pending.Count != 0)
            {
                cancel.ThrowIfCancellationRequested();
                string directory = pending.Pop();
                report(new("Looking for game folders", directory, result.Count / (double)folders.Count));
                foreach (string path in Entries(directory))
                {
                    if (Attributes(path) is not { } a || (a & FileAttributes.ReparsePoint) != 0) continue;
                    if ((a & FileAttributes.Directory) != 0) { pending.Push(path); continue; }
                    string name = Path.GetFileName(path);
                    if (!files.TryGetValue(name, out var list)) files[name] = list = new();
                    list.Add(path);
                }
            }
            byte[] buffer = new byte[1024 * 1024];
            var hashes = new Dictionary<string, (long Size, string Hash)>(Paths);
            bool SizeMatches(string path, InputFile required)
            {
                try { return required.AcceptsSize(new FileInfo(path).Length); }
                catch (Exception e) when (e is IOException or UnauthorizedAccessException) { return false; }
            }
            bool Matches(string path, InputFile required)
            {
                cancel.ThrowIfCancellationRequested();
                try
                {
                    if (!hashes.TryGetValue(path, out var value))
                    {
                        using var input = File.OpenRead(path);
                        using var hash = IncrementalHash.CreateHash(HashAlgorithmName.SHA256);
                        int count;
                        while ((count = input.Read(buffer)) != 0)
                        {
                            cancel.ThrowIfCancellationRequested(); hash.AppendData(buffer, 0, count);
                            report(new("Checking game folders", Path.GetRelativePath(folder, path), result.Count / (double)folders.Count));
                        }
                        value = (input.Length, Convert.ToHexString(hash.GetHashAndReset()));
                        hashes[path] = value;
                    }
                    return required.Accepts(value.Size, value.Hash);
                }
                catch (Exception e) when (e is IOException or UnauthorizedAccessException) { return false; }
            }
            foreach (var manifest in manifests)
            {
                // Reject incomplete/wrong-size sets before reading large archives.
                if (!manifest.Files.All(f => files.TryGetValue(Path.GetFileName(f.Path), out var list) && list.Any(p => SizeMatches(p, f)))) continue;
                if (verifyContents && !manifest.Files.All(f => files[Path.GetFileName(f.Path)].Any(p => SizeMatches(p, f) && Matches(p, f)))) continue;
                string profile = manifest.Locale switch { "ja" => "Japanese", "asian" => "Chinese / Korean", "ru" => "Russian", _ => "Western" };
                result.Add(new(folder, profile, manifest.Locale)); break;
            }
            if (!result.Any(c => Paths.Equals(c.Folder, folder)))
            {
                var closest = manifests.OrderByDescending(m => m.Files.Count(f => files.TryGetValue(Path.GetFileName(f.Path), out var list) && list.Any(p => SizeMatches(p, f))) / (double)m.Files.Count).FirstOrDefault();
                var issues = new List<string>();
                if (closest != null)
                    foreach (var file in closest.Files)
                    {
                        cancel.ThrowIfCancellationRequested();
                        if (!files.TryGetValue(Path.GetFileName(file.Path), out var list)) issues.Add(file.Path + " — Missing");
                        else if (!list.Any(p => SizeMatches(p, file))) issues.Add(file.Path + " — Wrong size; the file may be truncated or from another version");
                        else if (verifyContents && !list.Any(p => SizeMatches(p, file) && Matches(p, file))) issues.Add(file.Path + " — Checksum mismatch or unreadable file; check the extraction and game/update version");
                    }
                problems.Add(folder + $"\n{issues.Count} required files missing or invalid:\n" + string.Join("\n", issues));
            }
        }
        return new(result, problems);
    }
}
