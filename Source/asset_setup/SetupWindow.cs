namespace Catherine.AssetSetup;

sealed partial class SetupWindow : Form
{
    internal const string GamePrompt = "Select your extracted game files. The game version is detected automatically.";
    internal const string UpdatePrompt = "Select your extracted update files, please prepare your game and update files together or it may fail.";

    public int Result = 1;
    readonly Label heading = new() { Name = "SetupHeading", AutoSize = true, Dock = DockStyle.Fill, Text = "Catherine Full Body Setup", TextAlign = ContentAlignment.MiddleLeft, UseMnemonic = false, Margin = new(0) };
    readonly PictureBox logo = new() { Name = "SetupLogo", Size = new(100, 70), SizeMode = PictureBoxSizeMode.Zoom, Margin = new(0, 0, 18, 0), AccessibleName = "Catherine Full Body logo" };
    readonly Label stage = new() { Name = "SetupInstruction", AutoSize = true, Dock = DockStyle.Fill, Text = GamePrompt, UseMnemonic = false, Margin = new(0, 0, 0, 16) };
    readonly Label detail = new() { Name = "CurrentFile", Dock = DockStyle.Fill, AutoEllipsis = true, UseMnemonic = false, Margin = new(0, 0, 0, 18) };
    readonly ProgressBar bar = new() { Name = "SetupProgress", Dock = DockStyle.Fill, Maximum = 1000, Margin = new(0) };
    readonly ComboBox candidates = new() { Name = "SetupCandidates", Dock = DockStyle.Top, DropDownStyle = ComboBoxStyle.DropDownList, DrawMode = DrawMode.OwnerDrawFixed, Visible = false, IntegralHeight = false, DropDownHeight = 220 };
    readonly TextBox problems = new() { Name = "SetupProblems", Dock = DockStyle.Fill, Multiline = true, ReadOnly = true, ScrollBars = ScrollBars.Vertical, WordWrap = true, Visible = false, BackColor = Color.White };
    readonly Button log = new() { Name = "SetupOpenLog", Text = "Open Full Log", Size = new(144, 36), Margin = new(0, 0, 18, 0), Visible = false };
    readonly Button back = new() { Name = "SetupBack", Text = "Back", Size = new(128, 36), Margin = new(0, 0, 18, 0), Visible = false };
    enum Page { Progress, Selection, Candidates, Problems, Method, Containers }
    Page page;
    bool discovering;
    readonly Button action = new() { Name = "SetupAction", Text = "Cancel", Size = new(128, 36), Margin = new(0) };
    readonly Font bodyFont = new("Segoe UI", 11);
    readonly Font headingFont = new("Segoe UI", 18, FontStyle.Bold);
    readonly Icon setupIcon;
    readonly TableLayoutPanel layout, buttons;
    readonly List<Font> fittedFonts = new();
    readonly CancellationTokenSource cancellation = new();
    readonly CancellationToken cancelToken;
    readonly System.Windows.Forms.Timer progressTimer = new() { Interval = 50 };
    readonly object progressLock = new();
    readonly List<string> selectedFolders = new();
    readonly int[] attempts = new int[2];
    readonly Func<IWin32Window, bool, string?> chooseFolder;
    readonly Action<Action<ProgressState>, Func<bool, string?>, Action<string>, CancellationToken, IReadOnlyList<string>> runSetup;
    readonly string root;
    readonly Action<string> openTextFile;
    string problemReport = "";
    TaskCompletionSource<string?>? folderRequest;
    ProgressState? pendingProgress;
    string? scanError;
    bool selectingUpdate, complete;

    public SetupWindow(string root, string pack, List<string> sources, bool scanOnly, bool forcePacked, AssetManifest? profile=null)
        : this(root, (report, select, warn, token, extra) =>
            new Installer(root, pack, false, report, select, warn, token, true, profile).Run(sources.Concat(extra), scanOnly)) { EnableInstallWizard(); installContainer=source=>new Installer(root,pack,false,Report,SelectFolder,Warn,cancelToken,true,source.Profile).RunContainer(source); }

    internal SetupWindow(string root,
        Action<Action<ProgressState>, Func<bool, string?>, Action<string>, CancellationToken, IReadOnlyList<string>> runSetup,
        Func<IWin32Window, bool, string?>? chooseFolder = null, Action<string>? openTextFile = null)
    {
        this.root = root;
        cancelToken = cancellation.Token;
        this.openTextFile = openTextFile ?? (path => System.Diagnostics.Process.Start(new System.Diagnostics.ProcessStartInfo(path) { UseShellExecute = true }));
        this.runSetup = runSetup;
        this.chooseFolder = chooseFolder ?? PickFolder;
        SuspendLayout();
        Font = bodyFont;
        Text = "Catherine Full Body Setup";
        ClientSize = new(620, 325);
        FormBorderStyle = FormBorderStyle.FixedDialog;
        MaximizeBox = false;
        MinimizeBox = false;
        StartPosition = FormStartPosition.CenterScreen;
        // The same multi-resolution icon is compiled into Catherine.exe. Embed
        // it here too so the extracted setup and test hosts use that exact art.
        using (var stream = typeof(SetupWindow).Assembly.GetManifestResourceStream("Catherine.AssetSetup.Icon")!)
            setupIcon = new Icon(stream);
        Icon = setupIcon;
        ShowIcon = true;
        using (var stream = typeof(SetupWindow).Assembly.GetManifestResourceStream("Catherine.AssetSetup.Logo")!)
        using (var image = Image.FromStream(stream)) logo.Image = new Bitmap(image);
        heading.Font = headingFont;
        candidates.DrawItem += (_, e) =>
        {
            if (e.Index < 0) return;
            e.DrawBackground();
            TextRenderer.DrawText(e.Graphics, candidates.Items[e.Index]?.ToString() ?? "", candidates.Font, e.Bounds,
                e.ForeColor, TextFormatFlags.VerticalCenter | TextFormatFlags.SingleLine | TextFormatFlags.PathEllipsis | TextFormatFlags.NoPrefix);
            e.DrawFocusRectangle();
        };
        layout = new TableLayoutPanel { Name = "SetupLayout", Dock = DockStyle.Fill, ColumnCount = 1, RowCount = 5, Padding = new(32), Margin = new(0) };
        layout.ColumnStyles.Add(new(SizeType.Percent, 100));
        layout.RowStyles.Add(new(SizeType.AutoSize));
        layout.RowStyles.Add(new(SizeType.AutoSize));
        layout.RowStyles.Add(new(SizeType.Percent, 100));
        layout.RowStyles.Add(new(SizeType.Absolute, 24));
        layout.RowStyles.Add(new(SizeType.AutoSize));
        buttons = new TableLayoutPanel { Dock = DockStyle.Fill, AutoSize = true, ColumnCount = 4, RowCount = 1, Padding = new(0, 28, 0, 0), Margin = new(0) };
        buttons.ColumnStyles.Add(new(SizeType.Percent, 100));
        buttons.ColumnStyles.Add(new(SizeType.AutoSize));
        buttons.ColumnStyles.Add(new(SizeType.AutoSize));
        buttons.ColumnStyles.Add(new(SizeType.AutoSize));
        buttons.Controls.Add(log, 1, 0);
        buttons.Controls.Add(back, 2, 0);
        buttons.Controls.Add(action, 3, 0);
        var header = new TableLayoutPanel { Name = "SetupHeader", Dock = DockStyle.Fill, AutoSize = true, ColumnCount = 2, RowCount = 1, Margin = new(0, 0, 0, 26) };
        header.ColumnStyles.Add(new(SizeType.AutoSize));
        header.ColumnStyles.Add(new(SizeType.Percent, 100));
        header.Controls.Add(logo, 0, 0);
        header.Controls.Add(heading, 1, 0);
        layout.Controls.Add(header, 0, 0);
        layout.Controls.Add(stage, 0, 1);
        var content = new Panel { Name = "SetupContent", Dock = DockStyle.Fill, Margin = new(0, 0, 0, 8) };
        content.Controls.Add(detail);
        content.Controls.Add(problems);
        content.Controls.Add(candidates);
        InitializeInstallWizard(content);
        layout.Controls.Add(content, 0, 2);
        layout.Controls.Add(bar, 0, 3);
        layout.Controls.Add(buttons, 0, 4);
        Controls.Add(layout);
        InitializeTheme(header, content);
        action.TabIndex = 0;
        AcceptButton = action;
        action.Click += async (_, _) =>
        {
            if (discovering) { CancelSetup(); return; }
            if (page == Page.Containers) { await ImportContainer(); return; }
            if (page == Page.Candidates && candidates.SelectedItem is SourceCandidate candidate) SubmitFolder(candidate.Folder);
            else if (folderRequest != null) await OpenFolder();
            else CancelSetup();
        };
        back.Click += (_, _) => { if (page is Page.Containers || page == Page.Selection && useInstallWizard) ShowMethods(); else ShowSelection(); };
        log.Click += (_, _) => OpenFullLog();
        FormClosing += (_, e) => { if (!complete) { e.Cancel = true; CancelSetup(); } };
        progressTimer.Tick += (_, _) => FlushProgress();
        Shown += async (_, _) => await RunSetup();
        // Set the design DPI after fonts and controls are initialized. Setting
        // Font after enabling scaling can consume the initial scale pass before
        // the layout exists, leaving a tiny window with full-sized text.
        AutoScaleDimensions = new(96, 96);
        AutoScaleMode = AutoScaleMode.Dpi;
        ResumeLayout(true);
    }

    protected override void OnLoad(EventArgs e)
    {
        base.OnLoad(e);
        var available = Screen.FromControl(this).WorkingArea;
        int maxWidth = Math.Min(1280, available.Width);
        int maxHeight = Math.Min(720, available.Height);
        float scale = Math.Min(1f, Math.Min(maxWidth / (float)Width, maxHeight / (float)Height));
        if (scale < 1)
        {
            AutoScaleMode = AutoScaleMode.None;
            var body = new Font(bodyFont.FontFamily, bodyFont.Size * scale, bodyFont.Style);
            var title = new Font(headingFont.FontFamily, headingFont.Size * scale, headingFont.Style);
            fittedFonts.Add(body);
            fittedFonts.Add(title);
            Font = body;
            heading.Font = title;
            Scale(new SizeF(scale, scale));
        }
        candidates.ItemHeight = Font.Height + LogicalToDeviceUnits(12);
        MaximumSize = new(maxWidth, maxHeight);
        CenterToScreen();
    }

    static string? PickFolder(IWin32Window owner, bool update)
    {
        using var picker = new FolderBrowserDialog
        {
            Description = update ? "Select your extracted update files" : "Select your extracted game files",
            UseDescriptionForTitle = true,
            ShowNewFolderButton = false
        };
        return picker.ShowDialog(owner) == DialogResult.OK ? picker.SelectedPath : null;
    }

    protected override bool ProcessCmdKey(ref Message msg, Keys keyData)
    {
        if (keyData == Keys.Escape)
        {
            if(discovering){CancelSetup();return true;}
            if (page == Page.Containers) ShowMethods();
            else if (page is Page.Candidates or Page.Problems) ShowSelection();
            else CancelSetup();
            return true;
        }
        return base.ProcessCmdKey(ref msg, keyData);
    }

    void CancelSetup()
    {
        if (cancellation.IsCancellationRequested) return;
        cancellation.Cancel();
        action.Enabled = false;
        action.Text = "Cancelling…";
    }

    void ShowSelection()
    {
        if (useInstallWizard && !installMethodChosen && !selectingUpdate) { ShowMethods(); return; }
        HideInstallWizard();
        page = Page.Selection;
        back.Margin = new(0, 0, LogicalToDeviceUnits(18), 0);
        layout.RowStyles[3].Height = 24; buttons.Padding = new(0, 28, 0, 0);
        candidates.Visible = problems.Visible = back.Visible = log.Visible = false;
        detail.Visible = bar.Visible = action.Visible = true;
        stage.Text = selectingUpdate ? UpdatePrompt : GamePrompt;
        detail.Text = "";
        bar.Style = ProgressBarStyle.Continuous; bar.Value = 0;
        action.Text = "Open Folder"; action.Enabled = !cancellation.IsCancellationRequested;
        AcceptButton = action;
        action.Focus();
        if(useInstallWizard)back.Visible = true;
    }

    void ShowProblems(string message)
    {
        page = Page.Problems;
        back.Margin = new(0);
        layout.RowStyles[3].Height = 0; buttons.Padding = new(0, 12, 0, 0);
        detail.Visible = candidates.Visible = bar.Visible = action.Visible = false;
        problems.Visible = back.Visible = log.Visible = true;
        problemReport = message;
        stage.Text = "The selected files are incomplete, invalid, or unreadable.";
        var lines = message.Replace("\r\n", "\n").Split('\n');
        if (lines.Length > 2 && lines[1].Contains("required files are missing or invalid"))
        {
            stage.Text = lines[1]; message = string.Join("\n", lines.Skip(2));
        }
        problems.Text = message.Replace("\r\n", "\n").Replace("\n", Environment.NewLine);
        problems.SelectionStart = 0; problems.SelectionLength = 0;
        AcceptButton = back;
        back.Focus();
    }

    void OpenFullLog()
    {
        try
        {
            string path = Path.Combine(root, "assets-setup-report.txt");
            var report = new System.Text.StringBuilder("Catherine Full Body setup report\n\n").AppendLine(problemReport);
            foreach (string name in new[] { "assets-missing.txt", "assets-setup.log", "assets-errors.log" })
            {
                string source = Path.Combine(root, name);
                if (File.Exists(source)) report.AppendLine().AppendLine("--- " + name + " ---").AppendLine(File.ReadAllText(source));
            }
            File.WriteAllText(path, report.ToString());
            openTextFile(path);
        }
        catch (Exception error) when (error is IOException or UnauthorizedAccessException or System.ComponentModel.Win32Exception)
        {
            ShowProblems(problemReport + "\n\nCould not open the full log: " + error.Message);
        }
    }

    async Task OpenFolder()
    {
        if (folderRequest == null || discovering || cancellation.IsCancellationRequested) return;
        string? selected = chooseFolder(this, selectingUpdate);
        // Cancelling the picker leaves the setup screen ready for another choice.
        if (string.IsNullOrEmpty(selected)) return;
        discovering = true;
        page = Page.Progress;
        action.Text = "Cancel";
        detail.Visible = bar.Visible = true;
        bar.Style = ProgressBarStyle.Marquee;
        try
        {
            // Run the walk and checksum checks off the UI thread. The pending
            // folder request stays intact until a single set has been chosen.
            var folders = await Task.Run(() => SourceDiscovery.FindRoots(selected, ReportDiscovery, cancelToken));
            cancelToken.ThrowIfCancellationRequested();
            if (folders.Count <= 1)
            {
                SubmitFolder(folders.Count == 1 ? folders[0] : SourceDiscovery.Normalize(selected));
                return;
            }
            var search = await Task.Run(() => SourceDiscovery.CheckCandidates(root, folders, ReportDiscovery, cancelToken));
            var valid = search.Candidates;
            cancelToken.ThrowIfCancellationRequested();
            if (valid.Count == 1) { SubmitFolder(valid[0].Folder); return; }
            if (valid.Count == 0)
            {
                ShowProblems("No complete supported game set was found in:\n" + selected +
                    "\n\n" + string.Join("\n\n", search.Problems));
                return;
            }
            page = Page.Candidates;
            layout.RowStyles[3].Height = 0; buttons.Padding = new(0, 12, 0, 0);
            stage.Text = "Multiple valid folders have been found. Which one do you want to use?";
            detail.Visible = bar.Visible = false;
            candidates.Items.Clear(); candidates.Items.AddRange(valid.Cast<object>().ToArray());
            candidates.SelectedIndex = 0;
            candidates.DropDownWidth = Math.Min(Screen.FromControl(this).WorkingArea.Width - 40,
                Math.Max(candidates.Width, valid.Max(c => TextRenderer.MeasureText(c.ToString(), candidates.Font).Width) + 32));
            candidates.Visible = back.Visible = action.Visible = true;
            action.Text = "Choose"; AcceptButton = action;
            candidates.Focus();
        }
        catch (OperationCanceledException) { }
        catch (Exception error) when (error is IOException or UnauthorizedAccessException or ArgumentException)
        {
            ShowProblems(error.GetBaseException().Message);
        }
        finally { discovering = false; }
    }

    void ReportDiscovery(ProgressState progress)
    {
        cancelToken.ThrowIfCancellationRequested();
        Report(progress);
    }

    void SubmitFolder(string selected)
    {
        if (folderRequest == null || cancellation.IsCancellationRequested) return;
        selectedFolders.Add(selected);
        attempts[selectingUpdate ? 1 : 0]++;
        scanError = null;
        page = Page.Progress;
        HideInstallWizard();
        candidates.Visible = problems.Visible = back.Visible = log.Visible = false;
        detail.Visible = bar.Visible = action.Visible = true;
        stage.Text = selectingUpdate ? "Scanning update files…" : "Scanning game files…";
        detail.Text = selected;
        bar.Style = ProgressBarStyle.Marquee;
        action.Text = "Cancel";
        var request = folderRequest;
        folderRequest = null;
        request.TrySetResult(selected);
    }

    string? SelectFolder(bool update)
    {
        cancelToken.ThrowIfCancellationRequested();
        var request = new TaskCompletionSource<string?>(TaskCreationOptions.RunContinuationsAsynchronously);
        Invoke(() =>
        {
            lock (progressLock) pendingProgress = null;
            selectingUpdate = update;
            folderRequest = request;
            ShowSelection();
            if (scanError != null) ShowProblems(scanError);
            else if (attempts[update ? 1 : 0] > 0 || attempts.Sum() > 0)
            {
                string missing = Path.Combine(root, "assets-missing.txt");
                ShowProblems(File.Exists(missing) ? File.ReadAllText(missing) : "Some required files are still missing. Open another folder to continue.");
            }
        });
        string? selected=request.Task.WaitAsync(cancelToken).GetAwaiter().GetResult();
        if(containerInstalled)throw new ContainerInstalledException();
        return selected;
    }

    void Report(ProgressState progress)
    {
        lock (progressLock) pendingProgress = progress;
    }

    void FlushProgress()
    {
        ProgressState? progress;
        lock (progressLock) { progress = pendingProgress; pendingProgress = null; }
        if (progress == null || folderRequest != null && !discovering || cancellation.IsCancellationRequested) return;
        stage.Text = progress.Stage == "Scanning files"
            ? (selectingUpdate ? "Scanning update files…" : "Scanning game files…")
            : progress.Stage == "Checking game files" && selectingUpdate ? "Checking update files" : progress.Stage;
        detail.Text = progress.Detail;
        bar.Style = progress.Stage == "Scanning files" ? ProgressBarStyle.Marquee : ProgressBarStyle.Continuous;
        bar.Value = (int)(Math.Clamp(progress.Fraction, 0, 1) * bar.Maximum);
    }

    void Warn(string text)
    {
        File.AppendAllText(Path.Combine(root, "assets-setup.log"), DateTime.UtcNow.ToString("O") + " " + text + Environment.NewLine);
        if (text.StartsWith("Game files are required.") || text.StartsWith("Update files are required.")) return;
        if (text.StartsWith("Could not scan the selected folder."))
        {
            Invoke(() => scanError = text);
            return;
        }
        Invoke(() => MessageBox.Show(this, text, "Catherine asset setup", MessageBoxButtons.OK, MessageBoxIcon.Warning));
    }

    async Task RunSetup()
    {
        progressTimer.Start();
        try
        {
            while (true)
            {
                try
                {
                    var sources = selectedFolders.ToArray();
                    await Task.Run(() => runSetup(Report, SelectFolder, Warn, cancelToken, sources));
                    Result = 0;
                    break;
                }
                catch (ContainerInstalledException) { Result=0;break; }
                catch (OperationCanceledException) { throw; }
                catch (Exception error)
                {
                    File.AppendAllText(Path.Combine(root, "assets-errors.log"), DateTime.UtcNow + " " + error + Environment.NewLine);
                    scanError = error.GetBaseException().Message;
                    // Keep setup open and let the user choose another source.
                    await Task.Run(() => SelectFolder(false));
                }
            }
        }
        catch (OperationCanceledException) { Result = 2; }
        finally
        {
            if(containerOperation!=null)try{await containerOperation;}catch{ /* worker reports errors on its own page */ }
            progressTimer.Stop();
            complete = true;
            Close();
        }
    }

    protected override void Dispose(bool disposing)
    {
        base.Dispose(disposing);
        if (disposing)
        {
            logo.Image?.Dispose();
            setupIcon.Dispose();
            progressTimer.Dispose();
            cancellation.Dispose();
            headingFont.Dispose();
            bodyFont.Dispose();
            foreach (var font in fittedFonts) font.Dispose();
        }
    }
}
