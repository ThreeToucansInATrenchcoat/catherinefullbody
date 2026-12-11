using System.Text.Json;
using System.Text.Json.Serialization;
using System.Text.Json.Serialization.Metadata;
namespace Catherine.AssetSetup;
[JsonSerializable(typeof(AssetManifest))]
[JsonSerializable(typeof(AssetProfiles.Catalog))]
[JsonSerializable(typeof(AssetProfiles.Registry))]
[JsonSerializable(typeof(AssetFolder.Receipt))]
[JsonSerializable(typeof(PackageVerification.Cache))]
[JsonSerializable(typeof(Dictionary<string,string>))]
[JsonSerializable(typeof(string[]))]
partial class SetupJsonContext:JsonSerializerContext { }
static class SetupJson
{
 static JsonTypeInfo<T> Info<T>(JsonSerializerOptions? options) => (JsonTypeInfo<T>)(new SetupJsonContext(options??new JsonSerializerOptions()).GetTypeInfo(typeof(T))??throw new NotSupportedException(typeof(T).FullName));
 public static T? Deserialize<T>(string text,JsonSerializerOptions? options=null)=>System.Text.Json.JsonSerializer.Deserialize(text,Info<T>(options));
 public static string Serialize<T>(T value,JsonSerializerOptions? options=null)=>System.Text.Json.JsonSerializer.Serialize(value,Info<T>(options));
 public static byte[] SerializeToUtf8Bytes<T>(T value,JsonSerializerOptions? options=null)=>System.Text.Json.JsonSerializer.SerializeToUtf8Bytes(value,Info<T>(options));
}
