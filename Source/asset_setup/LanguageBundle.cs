using System.IO.Compression;
using System.Security.Cryptography;

namespace Catherine.AssetSetup;

static class LanguageBundle
{
    internal const string Name = "Catherine-Languages.zip";
    // Only extract from the exact distribution archive. Never delete individual user packs.
    internal const string Digest = "2A75E90A4A5C31462A223EF44F6660ACDE85A9D002962D8FA0309A049BF30814";
    static readonly string[] Codes = ["pt-BR", "pt-PT", "hi", "ar", "tr", "bn", "pa-Guru", "es-MX", "ur", "ru"];
    internal static string InstallRoot => Path.GetDirectoryName(Environment.ProcessPath!)!;
    internal static bool Available(string source) => File.Exists(Path.Combine(source, Name));

    internal static void Apply(string source, string root, int mask, CancellationToken token)
    {
        if (mask < 0 || mask >= 1 << Codes.Length) throw new ArgumentException("Invalid language selection.");
        token.ThrowIfCancellationRequested();
        if (mask == 0) return;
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
