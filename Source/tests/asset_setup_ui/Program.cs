using System.Security.Cryptography;
using System.Text.Json;
using Catherine.AssetSetup;

static class Program
{
    static string output = "";
    static string Resources()
    {
        foreach(string start in new[]{Directory.GetCurrentDirectory(),AppContext.BaseDirectory})
            for(var at=new DirectoryInfo(start);at!=null;at=at.Parent)
                if(File.Exists(Path.Combine(at.FullName,"Source/asset_setup/AssetSetup.csproj")))return Path.Combine(at.FullName,"Source/resources");
        throw new DirectoryNotFoundException("Cannot locate the source resource fixtures.");
    }
    static void Check(bool condition, string message) { if (!condition) throw new Exception(message); }
    static T Find<T>(Form form, string name) where T : Control => (T)form.Controls.Find(name, true).Single();
    static void Capture(Form form, string name)
    {
        using var bitmap = new Bitmap(form.Width, form.Height);
        form.DrawToBitmap(bitmap, new Rectangle(Point.Empty, form.Size));
        bitmap.Save(Path.Combine(output, name + ".png"));
    }

    static void CheckLayout(Form form, string page = "selection")
    {
        var work = Screen.FromControl(form).WorkingArea;
        Check(form.ShowIcon && form.Icon != null, "Setup titlebar icon is missing");
        using (var stream = typeof(SetupWindow).Assembly.GetManifestResourceStream("Catherine.AssetSetup.Icon")!)
        using (var expected = new Icon(stream))
        using (var expectedPixels = expected.ToBitmap())
        using (var actualPixels = form.Icon!.ToBitmap())
        {
            Check(actualPixels.Size == expectedPixels.Size, "Setup titlebar icon has the wrong dimensions");
            for (int y = 0; y < expectedPixels.Height; y++)
                for (int x = 0; x < expectedPixels.Width; x++)
                    Check(actualPixels.GetPixel(x, y) == expectedPixels.GetPixel(x, y), "Setup titlebar icon differs from Catherine.exe icon resource");
        }
        Check(form.Width <= Math.Min(1280, work.Width) && form.Height <= Math.Min(720, work.Height), "Window exceeds 720p bounds");
        Check(Math.Abs(form.Left + form.Width / 2 - work.Left - work.Width / 2) <= 4, "Not horizontally centered");
        Check(Math.Abs(form.Top + form.Height / 2 - work.Top - work.Height / 2) <= 4, "Not vertically centered");
        foreach (string name in new[] { "SetupLogo", "SetupHeading", "SetupInstruction" }.Concat(page == "selection" ? new[] { "CurrentFile", "SetupProgress", "SetupAction" } : page == "candidates" ? new[] { "SetupCandidates", "SetupBack", "SetupAction" } : new[] { "SetupProblems", "SetupOpenLog", "SetupBack" }))
        {
            var c = form.Controls.Find(name, true).Single();
            Check(c.Visible && c.Width > 0 && c.Height > 0, "Hidden/empty control: " + name);
            Check(c.Parent!.ClientRectangle.Contains(c.Bounds), "Clipped control: " + name);
        }
        var instruction = Find<Label>(form, "SetupInstruction");
        using var graphics = instruction.CreateGraphics();
        int height = TextRenderer.MeasureText(graphics, instruction.Text, instruction.Font, new Size(instruction.Width, int.MaxValue), TextFormatFlags.WordBreak | TextFormatFlags.NoPrefix).Height;
        Check(instruction.Height >= height, "Instruction text is clipped");
        var heading = Find<Label>(form, "SetupHeading");
        var logo = Find<PictureBox>(form, "SetupLogo");
        Check(logo.Image != null && logo.Right < heading.Left, "Logo absent or overlaps heading");
        int headingWidth = TextRenderer.MeasureText(graphics, heading.Text, heading.Font, Size.Empty, TextFormatFlags.SingleLine | TextFormatFlags.NoPrefix).Width;
        Check(heading.Width >= headingWidth, "Setup heading wrapped");
        var content = form.Controls.Find("SetupContent", true).Single();
        Check(instruction.RectangleToScreen(instruction.ClientRectangle).Bottom <= content.RectangleToScreen(content.ClientRectangle).Top, "Instruction overlaps the content");
        if (page == "selection")
        {
            var file = Find<Label>(form, "CurrentFile");
            var progress = Find<ProgressBar>(form, "SetupProgress");
            Check(file.RectangleToScreen(file.ClientRectangle).Bottom <= progress.RectangleToScreen(progress.ClientRectangle).Top, "Current file overlaps progress");
            Check(!Find<Button>(form, "SetupBack").Visible, "Back should be hidden on default setup");
        }
        else
        {
            Check(!Find<ProgressBar>(form, "SetupProgress").Visible && !Find<Label>(form, "CurrentFile").Visible, "Progress controls overlap alternate page");
            Check(Find<Button>(form, "SetupAction").Visible == (page == "candidates"), "Wrong alternate-page actions");
            var box = form.Controls.Find(page == "candidates" ? "SetupCandidates" : "SetupProblems", true).Single();
            var lastButton = Find<Button>(form, page == "candidates" ? "SetupAction" : "SetupBack");
            Check(Math.Abs(box.Parent!.PointToScreen(box.Location).X + box.Width - lastButton.Parent!.PointToScreen(lastButton.Location).X - lastButton.Width) <= 2, $"Box extends past the button edge: {box.Parent.PointToScreen(box.Location).X + box.Width} vs {lastButton.Parent.PointToScreen(lastButton.Location).X + lastButton.Width}");
            if (page == "candidates") Check(box.Height >= box.Font.Height + form.LogicalToDeviceUnits(10), "Dropdown field is too short");
            else Check(box.Height >= form.LogicalToDeviceUnits(65), "Problem list is too short");
        }
    }

    static void RunScenario(string name, SetupWindow form, Func<SetupWindow, int, int> drive)
    {
        using (form)
        using (var timer = new System.Windows.Forms.Timer { Interval = 25 })
        {
            Exception? failure = null;
            DateTime deadline = DateTime.UtcNow.AddSeconds(20);
            int step = 0;
            timer.Tick += (_, _) =>
            {
                try
                {
                    Check(DateTime.UtcNow < deadline, "Scenario timed out: " + name + " step " + step);
                    step = drive(form, step);
                }
                catch (Exception error) { failure = error; timer.Stop(); form.Close(); }
            };
            form.Shown += (_, _) => timer.Start();
            Application.Run(form);
            timer.Stop();
            if (failure != null) throw failure;
            File.AppendAllText(Path.Combine(output, "checks.txt"), name + " passed; result=" + form.Result + "\n");
        }
    }

    static void CheckDiscoveryAndSelection()
    {
        string root = Path.Combine(output, "discovery-install"); Directory.CreateDirectory(root);
        string broad = Path.Combine(output, "sets Ω");
        string first = Path.Combine(broad, "nested", "1.0 japanese");
        string second = Path.Combine(broad, "western");
        string incomplete = Path.Combine(broad, "broken");
        var payloads = new Dictionary<string, byte[]> {
            ["exefs/main"] = "main fixture"u8.ToArray(),
            ["romfs/data/system/image/image.bin"] = "romfs fixture"u8.ToArray(),
            ["romfs/data/update.bin"] = "update fixture"u8.ToArray()
        };
        var manifest = new { version = 1, files = payloads.Select((p, i) => new { path = p.Key, size = p.Value.Length,
            sha256 = Convert.ToHexString(SHA256.HashData(p.Value)), kind = "game", romfsOffset = i == 0 ? -1 : i * 100 }).ToArray(),
            modules = Array.Empty<object>(), shaders = Array.Empty<object>(), romfsSize = 400, romfsMetadata = Array.Empty<object>(), packageSha256 = Array.Empty<string>() };
        File.WriteAllText(Path.Combine(root, "assets-required.json"), JsonSerializer.Serialize(manifest));
        foreach (string folder in new[] { first, second, incomplete })
            foreach (var pair in payloads)
            {
                string path = Path.Combine(folder, pair.Key); Directory.CreateDirectory(Path.GetDirectoryName(path)!); File.WriteAllBytes(path, pair.Value);
            }
        File.Delete(Path.Combine(incomplete, "romfs/data/update.bin"));
        File.WriteAllText(Path.Combine(incomplete, "exefs/main"), "BAD");
        string deep = Path.Combine(first, "romfs/data/system/image");
        Check(SourceDiscovery.Normalize(deep + Path.DirectorySeparatorChar) == first, "Deep RomFS selection not normalized");
        Check(SourceDiscovery.Normalize(Path.Combine(first, "exefs")) == first, "ExeFS selection not normalized");
        Check(SourceDiscovery.Normalize(Path.Combine(broad, "myromfsbackup")) == Path.Combine(broad, "myromfsbackup"), "Substring treated as a path component");
        var roots = SourceDiscovery.FindRoots(broad, _ => { }, CancellationToken.None);
        Check(roots.Count == 3, "Deep discovery lost or duplicated a set");
        var search = SourceDiscovery.CheckCandidates(root, roots, _ => { }, CancellationToken.None);
        Check(search.Candidates.Count == 2 && search.Candidates.Any(c => c.Folder == first) && search.Candidates.Any(c => c.Folder == second), "Candidate checks included incomplete files");
        Check(search.Problems.Single().Contains("update.bin — Missing") && search.Problems.Single().Contains("main — Wrong size"), "Invalid-set diagnostics lack file-specific reasons");
        using (var cancelled = new CancellationTokenSource())
        {
            cancelled.Cancel();
            try { SourceDiscovery.FindRoots(broad, _ => { }, cancelled.Token); throw new Exception("Discovery ignored cancellation"); }
            catch (OperationCanceledException) { }
        }
        // Two incomplete roots must never be combined into a fabricated set.
        string halves = Path.Combine(output, "split sets");
        foreach (var pair in payloads)
        {
            string path = Path.Combine(halves, pair.Key.StartsWith("exefs") ? "one" : "two", pair.Key);
            Directory.CreateDirectory(Path.GetDirectoryName(path)!); File.WriteAllBytes(path, pair.Value);
        }
        Check(SourceDiscovery.CheckCandidates(root, SourceDiscovery.FindRoots(halves, _ => { }, CancellationToken.None), _ => { }, CancellationToken.None).Candidates.Count == 0, "Incomplete sets were merged");
        string cancelTree = Path.Combine(output, "cancel-deep-scan");
        for (int i = 0; i < 1500; i++) Directory.CreateDirectory(Path.Combine(cancelTree, i.ToString()));
        var scanning = new SetupWindow(root, (_, select, _, _, _) => select(false), (_, _) => cancelTree);
        RunScenario("cancel during asynchronous discovery", scanning, (form, step) =>
        {
            var action = Find<Button>(form, "SetupAction");
            if (step == 0 && action.Text == "Open Folder")
            {
                action.PerformClick();
                Check(action.Text == "Cancel", "Discovery did not expose cancellation");
                action.PerformClick(); return 1;
            }
            return step;
        });
        Check(scanning.Result == 2, "Discovery cancellation did not exit cleanly");
        string? chosen = null;
        var multiple = new SetupWindow(root, (report, select, warn, token, extra) =>
            new Installer(root, Path.Combine(root, "assets.pak"), false, report, update => { chosen = select(update); return chosen; }, text => { if (!text.StartsWith("assets.pak may be corrupt")) warn(text); }, token, true).Run(extra), (_, _) => broad);
        RunScenario("multiple sets, Back and Choose", multiple, (form, step) =>
        {
            var action = Find<Button>(form, "SetupAction"); var list = Find<ComboBox>(form, "SetupCandidates");
            if (step == 0 && action.Text == "Open Folder") { action.PerformClick(); return 1; }
            if (step == 1 && list.Visible)
            {
                CheckLayout(form, "candidates"); Check(list.Items.Count == 2, "Wrong chooser count");
                Capture(form, "multiple-folders"); Find<Button>(form, "SetupBack").PerformClick(); return 2;
            }
            if (step == 2 && action.Text == "Open Folder")
            {
                CheckLayout(form); Check(chosen == null, "Back submitted a set"); action.PerformClick(); return 3;
            }
            if (step == 3 && list.Visible)
            {
                list.SelectedIndex = list.Items.Cast<SourceCandidate>().ToList().FindIndex(c => c.Folder == second);
                action.PerformClick(); return 4;
            }
            return step;
        });
        Check(multiple.Result == 0 && chosen == second, "Choose failed to resume from the chosen root");
        Check(File.Exists(Path.Combine(root, "assets.pak")), "Choose did not continue the actual package build");
        Check(JsonSerializer.Deserialize<string[]>(File.ReadAllText(Path.Combine(root, "assets-sources.json")))!.SequenceEqual(new[] { second }), "Broad/unchosen folders contributed to the installation");
        foreach (string selected in new[] { deep, Path.Combine(first, "exefs"), Path.Combine(broad, "nested") })
        {
            string? resolved = null;
            var single = new SetupWindow(root, (_, select, _, _, _) => resolved = select(false), (_, _) => selected);
            RunScenario("single set " + Path.GetFileName(selected), single, (form, step) =>
            {
                Check(!Find<ComboBox>(form, "SetupCandidates").Visible, "Single/anchored selection showed chooser");
                if (step == 0 && Find<Button>(form, "SetupAction").Text == "Open Folder") { Find<Button>(form, "SetupAction").PerformClick(); return 1; }
                return step;
            });
            Check(single.Result == 0 && resolved == first, "Single set did not resume automatically");
        }
        string oneGood = Path.Combine(output, "one good plus invalid");
        Directory.CreateDirectory(oneGood);
        foreach (string folder in new[] { "good", "bad" }) foreach (var pair in payloads)
        {
            string path = Path.Combine(oneGood, folder, pair.Key); Directory.CreateDirectory(Path.GetDirectoryName(path)!); File.WriteAllBytes(path, pair.Value);
        }
        File.Delete(Path.Combine(oneGood, "bad", "exefs/main"));
        string? autoSelected = null;
        var auto = new SetupWindow(root, (_, select, _, _, _) => autoSelected = select(false), (_, _) => oneGood);
        RunScenario("one valid set among incomplete siblings", auto, (form, step) =>
        {
            Check(!Find<ComboBox>(form, "SetupCandidates").Visible, "One valid candidate showed chooser");
            if (step == 0 && Find<Button>(form, "SetupAction").Text == "Open Folder") { Find<Button>(form, "SetupAction").PerformClick(); return 1; }
            return step;
        });
        Check(autoSelected == Path.Combine(oneGood, "good"), "Did not automatically use the only valid set");
        // A selected file with correct size but altered contents needs a checksum explanation.
        byte[] changed = payloads["romfs/data/update.bin"].ToArray(); changed[0] ^= 1;
        File.WriteAllBytes(Path.Combine(incomplete, "romfs/data/update.bin"), changed);
        string invalidRoot = Path.Combine(output, "invalid-install"); Directory.CreateDirectory(invalidRoot);
        File.Copy(Path.Combine(root, "assets-required.json"), Path.Combine(invalidRoot, "assets-required.json"));
        string? openedLog = null;
        var bad = new SetupWindow(invalidRoot, (report, select, warn, token, extra) => new Installer(invalidRoot, Path.Combine(invalidRoot, "assets.pak"), false, report, select, warn, token, true).Run(extra), (_, _) => incomplete, path => openedLog = path);
        RunScenario("invalid checksums and sizes, Back", bad, (form, step) =>
        {
            var action = Find<Button>(form, "SetupAction");
            if (step == 0 && action.Text == "Open Folder") { action.PerformClick(); return 1; }
            if (step == 1 && Find<TextBox>(form, "SetupProblems").Visible)
            {
                CheckLayout(form, "problems");
                string text = Find<TextBox>(form, "SetupProblems").Text;
                Check(text.Contains("exefs/main — Wrong size") && text.Contains("romfs/data/update.bin — Checksum mismatch"), "Invalid-file explanation absent");
                Capture(form, "invalid-files");
                Find<Button>(form, "SetupOpenLog").PerformClick();
                Check(openedLog != null && openedLog.EndsWith(".txt") && File.ReadAllText(openedLog).Contains("Checksum mismatch"), "Open Full Log did not open the text report");
                Find<Button>(form, "SetupBack").PerformClick(); return 2;
            }
            if (step == 2 && action.Text == "Open Folder") { CheckLayout(form); form.Close(); return 3; }
            return step;
        });
        Check(bad.Result == 2 && !File.Exists(Path.Combine(invalidRoot, "assets.pak")), "Invalid files built a package or Back closed setup");
        foreach (string folder in new[] { first, second }) foreach (var pair in payloads)
            Check(File.ReadAllBytes(Path.Combine(folder, pair.Key)).SequenceEqual(pair.Value), "Discovery changed an original file");
    }

    static void CheckMethodTheme()
    {
        var window=new SetupWindow(output,(_,select,_,_,_)=>select(false));window.EnableInstallWizard();
        DateTime changed=DateTime.UtcNow;
        void Hover(Control control, bool enter) => typeof(Control).GetMethod(enter?"OnMouseEnter":"OnMouseLeave",System.Reflection.BindingFlags.Instance|System.Reflection.BindingFlags.NonPublic)!.Invoke(control,new object[]{EventArgs.Empty});
        RunScenario("themed choices and hover transfer",window,(form,step)=>
        {
            var first=Find<CatherineChoiceButton>(form,"ChooseContainers");var second=Find<CatherineChoiceButton>(form,"ChooseDecrypted");
            if(step==0 && first.Visible)
            {
                Check(first.Top==second.Top && first.Size==second.Size,"Choices not aligned");
                Check(first.RectangleToScreen(first.ClientRectangle).Right<second.RectangleToScreen(second.ClientRectangle).Left,"Choices overlap");
                Capture(form,"methods-neutral");Hover(first,true);changed=DateTime.UtcNow;return 1;
            }
            if(step==1 && (DateTime.UtcNow-changed).TotalMilliseconds>240)
            {
                Check(first.Highlight>.95f,"First choice hover did not animate");Capture(form,"methods-containers-hover");Hover(first,false);Hover(second,true);changed=DateTime.UtcNow;return 2;
            }
            if(step==2 && (DateTime.UtcNow-changed).TotalMilliseconds>240)
            {
                Check(second.Highlight>.95f && first.Highlight<.05f,"Hover did not transfer to decrypted files");Capture(form,"methods-decrypted-hover");form.Close();return 3;
            }
            return step;
        });
        Check(window.Result==2,"Closing themed choices did not cancel quietly");
    }

    static void CheckPackageIntegrity()
    {
        string path=Path.Combine(output,"modified-valid.pak");
        var contents=new Dictionary<string,byte[]> { ["main.image"]="modified executable"u8.ToArray(),["romfs/blocks/000000.bin"]="modded assets"u8.ToArray() };
        using(var directory=new MemoryStream())
        {
            using(var writer=new BinaryWriter(directory,System.Text.Encoding.UTF8,true))foreach(var pair in contents.OrderBy(p=>p.Key,StringComparer.Ordinal))
            {
                byte[] name=System.Text.Encoding.ASCII.GetBytes(pair.Key);writer.Write((ushort)name.Length);writer.Write(name);writer.Write((ulong)pair.Value.Length);writer.Write(Crc.Compute(pair.Value));writer.Write((ushort)0);
            }
            contents["catherine-pak.manifest"]=System.Text.Encoding.ASCII.GetBytes($"CATHERINE_PAK 1\nROMFS_SIZE 13\nBLOCK_SIZE 262144\nENTRY_COUNT 2\nDIRECTORY_CRC32 {Crc.Compute(directory.ToArray()):x8}\n");
        }
        using(var zip=System.IO.Compression.ZipFile.Open(path,System.IO.Compression.ZipArchiveMode.Create))foreach(var pair in contents){using var stream=zip.CreateEntry(pair.Key,System.IO.Compression.CompressionLevel.NoCompression).Open();stream.Write(pair.Value);}
        PackageVerification.VerifyIntegrity(path,CancellationToken.None,_=>{});
        byte[] bytes=File.ReadAllBytes(path),needle=contents["romfs/blocks/000000.bin"];
        int offset=bytes.AsSpan().IndexOf(needle);Check(offset>=0,"Missing CRC corruption fixture");bytes[offset]^=1;
        string corrupt=Path.Combine(output,"corrupt.pak");File.WriteAllBytes(corrupt,bytes);
        bool rejected=false;try{PackageVerification.VerifyIntegrity(corrupt,CancellationToken.None,_=>{});}catch(InvalidDataException){rejected=true;}
        Check(rejected,"Corrupt package was accepted");
        using var cancellation=new CancellationTokenSource();cancellation.Cancel();
        bool cancelled=false;try{PackageVerification.VerifyIntegrity(path,cancellation.Token,_=>{});}catch(OperationCanceledException){cancelled=true;}
        Check(cancelled,"Package verification ignored cancellation");
    }

    static void CheckMinimumInputsAndBaseLayout()
    {
        foreach(string name in new[]{"assets-required.json","assets-required-jpn.json","assets-required-asian.json"})
        {
            var manifest=AssetManifest.Load(Path.Combine(Resources(),name));
            Check(!manifest.Files.Any(f=>f.Path.EndsWith(".txt",StringComparison.OrdinalIgnoreCase)),"Unused text file remains required: "+name);
            Check(new[]{"main","sdk","subsdk0","subsdk1"}.All(n=>manifest.Files.Any(f=>f.Path=="exefs/"+n)),"Runtime module missing from requirements");
            Check(manifest.Shaders.Where(s=>s.Kind=="raw").All(s=>manifest.Files.Any(f=>f.Path==s.Path)),"Shader conversion source omitted");
            string probe=Path.Combine(output,name+".region-probe.pak");var blocks=new Dictionary<long,byte[]>();
            foreach(var segment in manifest.RomfsMetadata)
            {
                byte[] data=Convert.FromBase64String(segment.Data);long offset=segment.Offset;int copied=0;
                while(copied<data.Length){long index=offset/262144;if(!blocks.TryGetValue(index,out var block))blocks[index]=block=new byte[(int)Math.Min(262144,manifest.RomfsSize-index*262144)];int within=(int)(offset%262144),take=Math.Min(block.Length-within,data.Length-copied);data.AsSpan(copied,take).CopyTo(block.AsSpan(within));copied+=take;offset+=take;}
            }
            using(var zip=System.IO.Compression.ZipFile.Open(probe,System.IO.Compression.ZipArchiveMode.Create))foreach(var pair in blocks){using var stream=zip.CreateEntry($"romfs/blocks/{pair.Key:D6}.bin").Open();stream.Write(pair.Value);}
            using(var zip=System.IO.Compression.ZipFile.OpenRead(probe))Check(new PackageRegion(zip,manifest.RomfsSize).Detect()==manifest.Locale,"Wrong filename-based package region: "+name);
        }
        string input=Path.Combine(output,"shorter-base-movie.bin");File.WriteAllBytes(input,new byte[4]);
        byte[] header=new byte[80],table=new byte[32];
        BitConverter.GetBytes(80UL).CopyTo(header,56);BitConverter.GetBytes(32UL).CopyTo(header,64);BitConverter.GetBytes(512UL).CopyTo(header,72);BitConverter.GetBytes(8UL).CopyTo(table,16);
        var layout=new AssetManifest{Files=new(){new(){Path="romfs/movie.usm",Size=8,RomfsOffset=512}},RomfsMetadata=new(){new(){Offset=0,Data=Convert.ToBase64String(header)},new(){Offset=80,Data=Convert.ToBase64String(table)}}};
        var changed=RomfsLayout.ForInputs(layout,new Dictionary<string,string>{{"romfs/movie.usm",input}}).ToArray();
        Check(BitConverter.ToUInt64(Convert.FromBase64String(changed[1].Data),16)==4,"Shorter movie length not stored in RomFS");
        Check(BitConverter.ToUInt64(Convert.FromBase64String(layout.RomfsMetadata[1].Data),16)==8,"Source manifest was modified");
    }

    static void CheckContainerWizard()
    {
        string root=Path.Combine(output,"container-wizard"); Directory.CreateDirectory(root);
        foreach(string path in Directory.GetFiles(Resources(),"assets-*.json"))File.Copy(path,Path.Combine(root,Path.GetFileName(path)),true);
        string wrong=Path.Combine(root,"wrong.keys");File.WriteAllText(wrong,"header_key = "+new string('1',64));
        int keys=0;
        var window=new SetupWindow(root,(_,select,_,_,_)=>select(false));
        window.EnableInstallWizard();
        window.ChooseContainerFile=index=>index==0?(++keys==1?wrong:Path.Combine("C:/catherine",KeyFileNames.Primary)):index==1?"C:/catherine/game.nsp":"C:/catherine/update [CF9EBDD7].nsp";
        RunScenario("phased container installation and wrong-key recovery",window,(form,step)=>
        {
            var key=Find<Button>(form,"ContainerBrowse0"); var game=Find<Button>(form,"ContainerBrowse1"); var update=Find<Button>(form,"ContainerBrowse2");var install=Find<Button>(form,"SetupAction");
            if(step==0 && Find<Button>(form,"ChooseContainers").Visible){Capture(form,"input-method");Find<Button>(form,"ChooseContainers").PerformClick();return 1;}
            if(step==1 && key.Visible){Check(key.Enabled&&!game.Enabled&&!update.Enabled&&!install.Enabled,"Initial container controls not locked");Capture(form,"container-keys");key.PerformClick();return 2;}
            if(step==2 && game.Enabled){Check(!update.Enabled&&!install.Enabled,"Wrong controls enabled after keys");game.PerformClick();return 3;}
            if(step==3 && key.Enabled && !game.Enabled){Check(Find<Label>(form,"SetupInstruction").ForeColor==Color.Red,"Key failure missing red error");Capture(form,"container-wrong-keys");key.PerformClick();return 4;}
            if(step==4 && game.Enabled){game.PerformClick();return 5;}
            if(step==5 && update.Enabled){Check(install.Enabled,"Western base-only install is not available");Capture(form,"container-western-game");update.PerformClick();return 6;}
            if(step==6 && install.Enabled){Capture(form,"container-ready");Find<Button>(form,"SetupBack").PerformClick();return 7;}
            if(step==7 && Find<Button>(form,"ChooseDecrypted").Visible){Find<Button>(form,"ChooseDecrypted").PerformClick();return 8;}
            if(step==8 && install.Text=="Open Folder"){form.Close();return 9;}
            return step;
        });
        Check(window.Result==2,"Container wizard close did not cancel cleanly");
        bool installed=false;
        var direct=new SetupWindow(root,(_,select,_,_,_)=>select(false));direct.EnableInstallWizard();
        direct.ChooseContainerFile=index=>index==0?Path.Combine("C:/catherine",KeyFileNames.Primary):"C:/catherine/game.nsp";
        direct.SetContainerInstall(source=>
        {
            Check(source.ReadModules(CancellationToken.None).Count==4,"Modules did not prepare in memory");
            Check(source.InputLengths(CancellationToken.None).Count==source.Profile!.Files.Count,"Container inputs not available as streams");
            Check(!Directory.GetDirectories(root,"container-import-*").Any(),"Container import unpacked temporary files");installed=true;
        });
        RunScenario("direct container completion returns success",direct,(form,step)=>
        {
            if(step==0&&Find<Button>(form,"ChooseContainers").Visible){Find<Button>(form,"ChooseContainers").PerformClick();return 1;}
            if(step==1&&Find<Button>(form,"ContainerBrowse0").Enabled){Find<Button>(form,"ContainerBrowse0").PerformClick();return 2;}
            if(step==2&&Find<Button>(form,"ContainerBrowse1").Enabled){Find<Button>(form,"ContainerBrowse1").PerformClick();return 3;}
            if(step==3&&Find<Button>(form,"SetupAction").Enabled){Find<Button>(form,"SetupAction").PerformClick();return 4;}
            return step;
        });
        Check(installed&&direct.Result==0,"Direct container installation did not finish successfully");
    }

    [STAThread]
    static int Main(string[] args)
    {
        output = Path.GetFullPath(args[0]);
        Directory.CreateDirectory(output);
        try
        {
            Application.SetHighDpiMode(HighDpiMode.PerMonitorV2);
            Application.EnableVisualStyles();
            Application.SetCompatibleTextRenderingDefault(false);
            string inputs = Path.Combine(output, "source game and update Ω");
            Directory.CreateDirectory(inputs);
            string wrong = Path.Combine(output, "wrong source");
            Directory.CreateDirectory(wrong);
            File.WriteAllText(Path.Combine(wrong, "not & game.txt"), "not game data");
            var files = new List<object>();
            var before = new Dictionary<string, byte[]>();
            for (int i = 0; i < 2; i++)
            {
                string filename = i == 0 ? "game.bin" : "update.bin";
                byte[] bytes = System.Text.Encoding.UTF8.GetBytes(filename + " original fixture bytes");
                string path = Path.Combine(inputs, filename);
                File.WriteAllBytes(path, bytes);
                before[path] = bytes;
                files.Add(new { path = "romfs/" + filename, size = bytes.Length, sha256 = Convert.ToHexString(SHA256.HashData(bytes)), kind = i == 0 ? "game" : "update", romfsOffset = i * 100 });
            }
            string Manifest(string hash) => JsonSerializer.Serialize(new { version = 1, files, modules = Array.Empty<object>(), shaders = Array.Empty<object>(), romfsSize = 300, romfsMetadata = Array.Empty<object>(), packageSha256 = Array.Empty<string>(), canonicalPackageSha256 = hash });
            string seed = Path.Combine(output, "seed"); Directory.CreateDirectory(seed);
            File.WriteAllText(Path.Combine(seed, "assets-required.json"), Manifest(""));
            new Installer(seed, Path.Combine(seed, "assets.pak"), true, _ => { }, _ => null, _ => { }, CancellationToken.None, true).Run(new[] { inputs });
            string hash = Convert.ToHexString(SHA256.HashData(File.ReadAllBytes(Path.Combine(seed, "assets.pak"))));
            string root = Path.Combine(output, "interactive"); Directory.CreateDirectory(root);
            File.WriteAllText(Path.Combine(root, "assets-required.json"), Manifest(hash));
            if (args.Contains("--preview"))
            {
                using var preview = new SetupWindow(root, Path.Combine(root, "preview.pak"), new(), false, true);
                Application.Run(preview);
                return preview.Result;
            }
            int chooserCalls = 0;
            var trace = new List<string>();
            var window = new SetupWindow(root, (report, select, warn, token, extra) =>
                new Installer(root, Path.Combine(root, "assets.pak"), false, p => { report(p); Thread.Sleep(70); }, select, warn, token, true).Run(extra),
                (_, _) => ++chooserCalls switch { 1 => null, 2 => wrong, _ => inputs });
            Find<Label>(window, "SetupInstruction").TextChanged += (_, _) => trace.Add(Find<Label>(window, "SetupInstruction").Text);
            Find<Label>(window, "CurrentFile").TextChanged += (_, _) => trace.Add(Find<Label>(window, "CurrentFile").Text);
            RunScenario("manual folder selection, scan progress and retry", window, (form, step) =>
            {
                var open = Find<Button>(form, "SetupAction");
                bool waiting = open.Enabled && open.Text == "Open Folder";
                if (step == 0 && waiting)
                {
                    Check(chooserCalls == 0, "Folder picker opened automatically"); CheckLayout(form); Capture(form, "choose-files");
                    open.PerformClick(); Check(open.Enabled && open.Text == "Open Folder" && chooserCalls == 1, "Picker cancel closed setup"); return 1;
                }
                if (step == 1 && waiting) { open.PerformClick(); Check(open.Enabled && open.Text == "Cancel", "Scan action did not switch to Cancel"); return 2; }
                if (step == 2 && Find<TextBox>(form, "SetupProblems").Visible)
                {
                    CheckLayout(form, "problems");
                    Check(Find<TextBox>(form, "SetupProblems").Text.Contains("romfs/game.bin — Missing"), "Missing paths/reasons absent");
                    Capture(form, "missing-files"); Find<Button>(form, "SetupBack").PerformClick(); return 3;
                }
                if (step == 3 && waiting)
                {
                    Check(Find<Label>(form, "SetupInstruction").Text == SetupWindow.GamePrompt, "Retry prompt not restored");
                    Check(trace.Contains("not & game.txt"), "Scanning filename was not displayed");
                    Capture(form, "retry-files"); open.PerformClick(); return 4;
                }
                if (step == 4 && Find<Label>(form, "CurrentFile").Text.EndsWith("game.bin")) { Check(open.Enabled && open.Text == "Cancel", "Cancel unavailable during scan"); Capture(form, "scanning-files"); return 5; }
                return step;
            });
            Check(window.Result == 0 && chooserCalls == 3, "Interactive install did not complete");
            Check(trace.Any(s => s.Contains("Scanning game files")) && trace.Any(s => s.Contains("game.bin")), "No live scan status");
            Check(File.Exists(Path.Combine(root, "assets.pak")), "No installed package");
            foreach (var pair in before) Check(File.ReadAllBytes(pair.Key).SequenceEqual(pair.Value), "Source game file modified");

            string cancelRoot = Path.Combine(output, "cancel"); Directory.CreateDirectory(cancelRoot);
            var cancel = new SetupWindow(cancelRoot, (_, select, _, _, _) => select(false));
            RunScenario("close while waiting for folder", cancel, (form, step) => { if (Find<Button>(form, "SetupAction").Text == "Open Folder") form.Close(); return step; });
            Check(cancel.Result == 2, "Waiting cancellation did not exit");

            var busy = new SetupWindow(cancelRoot, (_, select, _, token, _) =>
            {
                select(false);
                token.WaitHandle.WaitOne();
                token.ThrowIfCancellationRequested();
            }, (_, _) => inputs);
            RunScenario("one button opens folder then cancels work", busy, (form, step) =>
            {
                var button = Find<Button>(form, "SetupAction");
                if (step == 0 && button.Text == "Open Folder") { button.PerformClick(); return 1; }
                if (step == 1 && button.Text == "Cancel") { button.PerformClick(); return 2; }
                return step;
            });
            Check(busy.Result == 2, "Working action did not cancel");

            int runs = 0;
            var retry = new SetupWindow(cancelRoot, (_, _, _, _, extra) => { if (++runs == 1) throw new IOException("Synthetic unreadable source"); Check(extra.Contains(inputs), "Retry did not use the selected source"); }, (_, _) => inputs);
            RunScenario("failed scan returns to file selection", retry, (form, step) =>
            {
                if (step == 0 && Find<TextBox>(form, "SetupProblems").Visible)
                {
                    Check(Find<TextBox>(form, "SetupProblems").Text.Contains("Synthetic unreadable"), "Failure detail missing");
                    Capture(form, "read-error"); Find<Button>(form, "SetupBack").PerformClick(); return 1;
                }
                if (step == 1 && Find<Button>(form, "SetupAction").Text == "Open Folder")
                {
                    Check(Find<Label>(form, "SetupInstruction").Text == SetupWindow.GamePrompt, "Back did not restore select prompt");
                    Find<Button>(form, "SetupAction").PerformClick(); return 2;
                }
                return step;
            });
            Check(retry.Result == 0 && runs == 2, "Failure retry did not complete");
            CheckMethodTheme();
            CheckDiscoveryAndSelection();
            CheckPackageIntegrity();
            CheckMinimumInputsAndBaseLayout();
            if(args.Contains("--containers"))CheckContainerWizard();
            File.WriteAllText(Path.Combine(output, "result.json"), JsonSerializer.Serialize(new { passed = true, centered = true, single_action_on_default_page = true, multiple_valid_set_chooser = true, nested_folder_correction = true, file_specific_errors = true, back_navigation = true, full_log_txt_open = true, chosen_set_builds_alone = true, open_when_waiting_cancel_when_working = true, working_cancel_exits = true, manual_folder_open = true, folder_cancel_keeps_setup = true, scan_filename_visible = true, invalid_folder_retries = true, failure_retries = true, cancel_exits = true, original_sources_unchanged = true }));
            return 0;
        }
        catch (Exception error) { File.WriteAllText(Path.Combine(output, "failure.txt"), error.ToString()); return 1; }
    }
}
