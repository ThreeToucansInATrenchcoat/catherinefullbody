using System.Security.Cryptography;
using System.Runtime.InteropServices;
using LibHac.Common;
using LibHac.Common.Keys;
using LibHac.Fs;
using LibHac.Fs.Fsa;
using LibHac.FsSystem;
using LibHac.FsSrv;
using LibHac.Ncm;
using LibHac.Spl;
using LibHac.Tools.Es;
using LibHac.Tools.Fs;
using LibHac.Tools.FsSystem;
using LibHac.Tools.FsSystem.NcaUtils;
using LibHac.Tools.Ncm;
using LibHac.Util;
using Path = System.IO.Path;

namespace Catherine.AssetSetup;

// Keys stay in memory and are never copied to the installation or written to logs.
sealed class ContainerSource : IDisposable, IGameAssetSource
{
    readonly List<IDisposable> owned = new();
    readonly KeySet keys;
    readonly string root;
    Nca? game, update;
    IFileSystem? mountedCode,mountedData;
    Dictionary<string,byte[]>? modules;
    ulong titleId;
    public AssetManifest? Profile { get; private set; }
    public bool SupportsUpdate => Profile?.Locale == "western";
    public bool Ready => game != null;

    public ContainerSource(string root, string keyFile)
    {
        this.root = root;
        if (!File.Exists(keyFile)) throw new IOException($"Select your {KeyFileNames.Primary} file first.");
        if (new FileInfo(keyFile).Length > 1024 * 1024) throw new IOException($"The selected key file is too large. Select {KeyFileNames.Primary}.");
        try
        {
            // Reject malformed text before passing it to the reader, and never attach
            // a library key logger (its diagnostic messages can include key values).
            ValidateKeyText(keyFile);
            string titles = Path.Combine(Path.GetDirectoryName(Path.GetFullPath(keyFile))!, "title.keys");
            if(File.Exists(titles))ValidateKeyText(titles);
            keys = ExternalKeyReader.ReadKeyFile(keyFile, File.Exists(titles) ? titles : null);
            if (keys.HeaderKey.DataRo.ToArray().All(b => b == 0))
                throw new IOException($"The key file does not contain an NCA header key. Select a valid {KeyFileNames.Primary} file.");
        }
        catch (IOException) { throw; }
        catch { throw new IOException($"Could not read the key file. Select a valid {KeyFileNames.Primary} file."); }
    }

    static void ValidateKeyText(string path)
    {
        if(new FileInfo(path).Length>1024*1024)throw new IOException("The key file is too large.");
        foreach(string raw in File.ReadLines(path))
        {
            string line=raw.Split('#')[0].Trim();if(line.Length==0)continue;
            int equals=line.IndexOf('=');string value=equals<0?"":line[(equals+1)..].Trim();
            if(equals<=0||value.Length==0||value.Length%2!=0||!value.All(Uri.IsHexDigit))
                throw new IOException($"The key file is malformed. Select valid {KeyFileNames.Primary} and title.keys files.");
        }
    }

    T Own<T>(T value) where T : IDisposable { owned.Add(value); return value; }
    static Stream Open(IFileSystem fs, string path)
    {
        using UniqueRef<IFile> file = new();
        fs.OpenFile(ref file.Ref, path.ToU8Span(), OpenMode.Read).ThrowIfFailure();
        return file.Release().AsStream();
    }

    (Nca Program, Cnmt Metadata) ReadContainer(string filename, bool patch, CancellationToken cancel)
    {
        string extension = Path.GetExtension(filename);
        if (!(extension.Equals(".nsp", StringComparison.OrdinalIgnoreCase) ||
              !patch && extension.Equals(".xci", StringComparison.OrdinalIgnoreCase)))
            throw new IOException(patch ? "The update must be an NSP file." : "Select a base-game NSP or XCI file.");
        var storage = Own(new StreamStorage(File.OpenRead(filename), false));
        IFileSystem fs;
        if (extension.Equals(".xci", StringComparison.OrdinalIgnoreCase))
            fs = Own(new Xci(keys, storage).OpenPartition(XciPartitionType.Secure));
        else
        {
            var partition = Own(new PartitionFileSystem());
            partition.Initialize(storage).ThrowIfFailure(); fs = partition;
        }
        var entries = fs.EnumerateEntries().Where(e => e.Type == DirectoryEntryType.File).ToArray();
        foreach (var entry in entries.Where(e => e.Name.EndsWith(".tik", StringComparison.OrdinalIgnoreCase)))
        {
            cancel.ThrowIfCancellationRequested();
            if (entry.Size > 1024 * 1024) throw new IOException("The container has an invalid ticket.");
            using var stream = Open(fs, entry.FullPath);
            var ticket = new Ticket(stream);
            byte[]? key = ticket.GetTitleKey(keys);
            if (key != null && key.Length == 16)
                keys.ExternalKeySet.Add(MemoryMarshal.Read<RightsId>(ticket.RightsId), MemoryMarshal.Read<AccessKey>(key)).ThrowIfFailure();
        }
        var metadata = new List<Cnmt>();
        foreach (var entry in entries.Where(e => e.Name.EndsWith(".nca", StringComparison.OrdinalIgnoreCase)))
        {
            cancel.ThrowIfCancellationRequested();
            var nca = new Nca(keys, Own(new StreamStorage(Open(fs, entry.FullPath), false)));
            if(nca.Header.ContentType!=NcaContentType.Meta)continue;
            using var metaFs = nca.OpenFileSystem(NcaSectionType.Data, IntegrityCheckLevel.ErrorOnInvalid);
            foreach (var cnmtEntry in metaFs.EnumerateEntries().Where(e => e.Name.EndsWith(".cnmt", StringComparison.OrdinalIgnoreCase)))
            {
                using var cnmtStream = Open(metaFs, cnmtEntry.FullPath);
                metadata.Add(new Cnmt(cnmtStream));
            }
        }
        var wanted = metadata.Where(m => m.Type == (patch ? ContentMetaType.Patch : ContentMetaType.Application)).ToArray();
        if (wanted.Length != 1) throw new IOException(patch ? "Select an NSP containing one game update." : "Select a base game, rather than an update or DLC NSP.");
        var meta = wanted[0];
        if (patch && (meta.ApplicationTitleId != titleId || meta.TitleVersion.Version != 65536))
            throw new IOException("Select the Western Catherine Full Body 1.01 update for this base game.");
        var program = meta.ContentEntries.SingleOrDefault(e => e.Type == LibHac.Ncm.ContentType.Program)
            ?? throw new IOException("The container does not contain a game program.");
        string name = Convert.ToHexString(program.NcaId) + ".nca";
        var programEntry = entries.SingleOrDefault(e => e.Name.Equals(name, StringComparison.OrdinalIgnoreCase))
            ?? throw new IOException("The container is incomplete: its program NCA is missing.");
        return (new Nca(keys, Own(new StreamStorage(Open(fs, programEntry.FullPath), false))), meta);
    }

    public void ScanGame(string path, CancellationToken cancel)
    {
        game = update = null; Profile = null;mountedCode=mountedData=null;modules=null;
        var content = ReadContainer(path, false, cancel);
        using var fs = content.Program.OpenFileSystem(NcaSectionType.Code, IntegrityCheckLevel.ErrorOnInvalid);
        using var main = Open(fs, "/main");
        // Only the small executable is needed to identify the region at this step.
        string hash = Convert.ToHexString(SHA256.HashData(main));
        Profile = AssetProfiles.Manifests.Where(n => n != AssetProfiles.Manifest("ru"))
            .Select(n => Path.Combine(root, n)).Where(File.Exists).Select(AssetManifest.Load)
            .SingleOrDefault(m => m.Files.Any(f => f.Path == "exefs/main" && f.Accepts(main.Length, hash)))
            ?? throw new IOException("This is not a supported Catherine Full Body base game.");
        game = content.Program; titleId = content.Metadata.TitleId;
    }

    public void ScanUpdate(string path, CancellationToken cancel)
    {
        if(game==null)throw new IOException("Select the base game first.");
        if(!SupportsUpdate)return; // A launcher may supply an irrelevant update path.
        update = null;mountedCode=mountedData=null;modules=null;
        var content = ReadContainer(path, true, cancel);
        // Reading patched data here catches wrong keys or a mismatched update before packaging.
        using var fs = game.OpenFileSystemWithPatch(content.Program, NcaSectionType.Data, IntegrityCheckLevel.ErrorOnInvalid);
        using var probe = Open(fs, "/data/Base.cpk");
        var expected = Profile!.Files.Single(f => f.Path == "romfs/data/Base.cpk");
        if (!expected.AcceptsSize(probe.Length)) throw new IOException("The selected update is not the supported Western 1.01 update.");
        byte[] prefix = new byte[64]; probe.ReadExactly(prefix);
        update = content.Program;
    }

    public Stream OpenFile(string path)
    {
        if (!Ready || Profile == null || game == null) throw new IOException("Select the base game before installing.");
        bool code=path.StartsWith("exefs/",StringComparison.Ordinal);
        if(!code&&!path.StartsWith("romfs/",StringComparison.Ordinal))throw new IOException("Invalid game input path.");
        ref IFileSystem? mounted=ref (code?ref mountedCode:ref mountedData);
        var section=code?NcaSectionType.Code:NcaSectionType.Data;
        mounted??=Own(update!=null?game.OpenFileSystemWithPatch(update,section,IntegrityCheckLevel.ErrorOnInvalid):game.OpenFileSystem(section,IntegrityCheckLevel.ErrorOnInvalid));
        return Open(mounted,"/"+path[(path.IndexOf('/')+1)..]);
    }

    public IReadOnlyDictionary<string,long> InputLengths(CancellationToken cancel)
    {
        var result=new Dictionary<string,long>(StringComparer.Ordinal);
        foreach(var file in Profile!.Files)
        {
            cancel.ThrowIfCancellationRequested();using var input=OpenFile(file.Path);
            if(!file.AcceptsSize(input.Length))throw new IOException("Unexpected game file size: "+file.Path);
            result[file.Path]=input.Length;
        }
        return result;
    }

    public IReadOnlyDictionary<string,byte[]> ReadModules(CancellationToken cancel)
    {
        if(modules!=null)return modules;
        var loaded=new Dictionary<string,byte[]>(StringComparer.Ordinal);
        foreach(var file in Profile!.Files.Where(f=>f.Path.StartsWith("exefs/",StringComparison.Ordinal)))
        {
            cancel.ThrowIfCancellationRequested();using var input=OpenFile(file.Path);
            if(input.Length>32*1024*1024||!file.AcceptsSize(input.Length))throw new IOException("Invalid game module size: "+file.Path);
            byte[] bytes=new byte[(int)input.Length];input.ReadExactly(bytes);
            if(!file.Accepts(bytes.Length,Convert.ToHexString(SHA256.HashData(bytes))))throw new IOException("Unsupported game module: "+file.Path);
            loaded.Add(file.Path,bytes);
        }
        modules=loaded;return modules;
    }

    public void Dispose()
    {
        for (int i = owned.Count - 1; i >= 0; --i) owned[i].Dispose();
        owned.Clear(); keys.ExternalKeySet.Clear();
    }
}
