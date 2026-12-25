using System.IO.Compression;
using System.Net.Http;
using System.Security.Cryptography;

namespace Catherine.AssetSetup;

static class LanguageBundle
{
    internal const string Name = "Catherine-Languages.zip";
    // Only extract from the exact distribution archive. Never delete individual user packs.
    internal const string Digest = "2A75E90A4A5C31462A223EF44F6660ACDE85A9D002962D8FA0309A049BF30814";
    static readonly string[] Codes = ["pt-BR", "pt-PT", "hi", "ar", "tr", "bn", "pa-Guru", "es-MX", "ur", "ru"];
    internal static string InstallRoot => Path.GetDirectoryName(Environment.ProcessPath!)!;
    internal const string DownloadUrl = "https://github.com/ThreeToucansInATrenchcoat/catherinefullbody/releases/latest/download/Catherine-Languages.zip";
    static readonly HttpClient http = new() { Timeout = TimeSpan.FromSeconds(30) };
    static readonly HashSet<string> attempted = new(StringComparer.Ordinal);
    internal static bool Available(string source)
    {
        try { using var stream = File.OpenRead(Path.Combine(source, Name)); return Convert.ToHexString(SHA256.HashData(stream)) == Digest; }
        catch (IOException) { return false; }
        catch (UnauthorizedAccessException) { return false; }
    }

    // Optional download. Network or write failures must never block game installation.
    internal static bool Prepare(string source, CancellationToken token, HttpClient? client = null)
    {
        token.ThrowIfCancellationRequested();
        if (Available(source)) return true;
        string key = Path.GetFullPath(source);
        lock (attempted) { if (!attempted.Add(key)) return false; }
        using var deadline = CancellationTokenSource.CreateLinkedTokenSource(token);
        deadline.CancelAfter(TimeSpan.FromSeconds(30));
        var downloadToken = deadline.Token;
        string temp = Path.Combine(source, Name + "." + Guid.NewGuid().ToString("N") + ".download");
        try
        {
            using var response = (client ?? http).GetAsync(DownloadUrl, HttpCompletionOption.ResponseHeadersRead, downloadToken).GetAwaiter().GetResult();
            response.EnsureSuccessStatusCode();
            using (var input = response.Content.ReadAsStream(downloadToken))
            using (var output = new FileStream(temp, FileMode.CreateNew, FileAccess.Write, FileShare.None))
            {
                byte[] buffer = new byte[65536]; long total = 0; int count;
                while ((count = input.ReadAsync(buffer.AsMemory(), downloadToken).AsTask().GetAwaiter().GetResult()) != 0)
                {
                    total += count;
                    if (total > 32 * 1024 * 1024) throw new IOException("Language download is too large.");
                    output.Write(buffer, 0, count);
                }
            }
            using (var stream = File.OpenRead(temp))
                if (Convert.ToHexString(SHA256.HashData(stream)) != Digest) return false;
            // Preserve an existing file supplied by the player.
            if (File.Exists(Path.Combine(source, Name))) return Available(source);
            File.Move(temp, Path.Combine(source, Name));
            return true;
        }
        catch (OperationCanceledException) when (!token.IsCancellationRequested) { return false; }
        catch (HttpRequestException) { return false; }
        catch (IOException) { return false; }
        catch (UnauthorizedAccessException) { return false; }
        finally { try { File.Delete(temp); } catch (IOException) { } catch (UnauthorizedAccessException) { } }
    }

    internal static void Apply(string source, string root, int mask, CancellationToken token)
    {
        if (mask < 0 || mask >= 1 << Codes.Length) throw new ArgumentException("Invalid language selection.");
        token.ThrowIfCancellationRequested();
        if (mask == 0) return;
        if (File.Exists(Path.Combine(source, Name)) && !Available(source))
            throw new InvalidDataException("The language bundle does not match this build. Download it from the release.");
        if (!Prepare(source, token)) return;
        string path = Path.Combine(source, Name);
        if (!File.Exists(path))
        {
            for (int i=0; i<Codes.Length; i++)
                if ((mask & (1 << i)) != 0 && !Installed(root, Codes[i]+".pak") && !Installed(source, Codes[i]+".pak"))
                    throw new IOException("Restore Catherine-Languages.zip from the release to install additional languages.");
            return;
        }
        string folder = Path.Combine(root, "LanguagePacks");
        if (new FileInfo(path).LinkTarget != null || new DirectoryInfo(folder).LinkTarget != null)
            throw new IOException("Language setup cannot use linked files or folders.");
        using (var stream = File.OpenRead(path))
        {
            if (Convert.ToHexString(SHA256.HashData(stream)) != Digest)
                throw new InvalidDataException("The language bundle does not match this build. Restore it from the release.");
            stream.Position = 0;
            using var zip = new ZipArchive(stream, ZipArchiveMode.Read);
            for (int i=0; i<Codes.Length; i++)
            {
                token.ThrowIfCancellationRequested();
                string file = Codes[i]+".pak";
                if ((mask & (1 << i)) == 0 || Installed(root,file) || Installed(source,file)) continue;
                Directory.CreateDirectory(folder);
                string temp = Path.Combine(folder, Path.GetRandomFileName());
                try
                {
                    zip.GetEntry(file)!.ExtractToFile(temp);
                    File.Move(temp, Path.Combine(folder,file));
                }
                finally { File.Delete(temp); }
            }
        }
    }

    static bool Installed(string root, string file) =>
        File.Exists(Path.Combine(root,"LanguagePacks",file)) || File.Exists(Path.Combine(root,file));
}
