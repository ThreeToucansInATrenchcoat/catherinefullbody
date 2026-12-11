namespace Catherine.AssetSetup;

// Both container and extracted inputs feed the same validating package writer.
interface IGameAssetSource
{
    Stream OpenFile(string path);
    IReadOnlyDictionary<string, long> InputLengths(CancellationToken cancel);
    IReadOnlyDictionary<string, byte[]> ReadModules(CancellationToken cancel);
}
