using System.Globalization;
namespace Catherine.AssetSetup;
static class LauncherProgress {
 public static ProgressState ContainerState(ProgressState state)=>state with {Fraction=state.Stage switch {
  "Preparing game modules"=>0.02,
  "Building assets.pak"=>0.05+0.80*Math.Clamp(state.Fraction,0,1),
  "Generating Vulkan shaders"=>0.85+0.13*Math.Clamp(state.Fraction,0,1),
  "Saving Vulkan shaders"=>0.98+0.02*Math.Clamp(state.Fraction,0,1),
  _=>0.01
 }};
 public static void Report(ProgressState state) {
  string message=(state.Stage+": "+state.Detail).Replace('\r',' ').Replace('\n',' ');
  Console.WriteLine("progress "+Math.Clamp(state.Fraction,0,1).ToString("0.000",CultureInfo.InvariantCulture)+" "+message);
  Console.Out.Flush();
 }
}
