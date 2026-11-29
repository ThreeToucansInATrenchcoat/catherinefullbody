namespace Catherine.AssetSetup;

sealed class SetupWindow : Form
{
    internal const string GamePrompt = "Select your extracted game files. The game version is detected automatically.";
    internal const string UpdatePrompt = "Select your extracted update files, please prepare your game and update files together or it may fail.";

    public int Result = 1;
    readonly Label heading = new() { Name = "SetupHeading", AutoSize = true, Dock = DockStyle.Fill, Text = "Catherine Full Body Setup", TextAlign = ContentAlignment.MiddleLeft, UseMnemonic = false, Margin = new(0) };
    readonly PictureBox logo = new() { Name = "SetupLogo", Size = new(100, 70), SizeMode = PictureBoxSizeMode.Zoom, Margin = new(0, 0, 18, 0), AccessibleName = "Catherine Full Body logo" };
    readonly Label stage = new() { Name = "SetupInstruction", AutoSize = true, Dock = DockStyle.Fill, Text = GamePrompt, UseMnemonic = false, Margin = new(0, 0, 0, 16) };
    readonly Label detail = new() { Name = "CurrentFile", Dock = DockStyle.Fill, AutoEllipsis = true, UseMnemonic = false, Margin = new(0, 0, 0, 18) };
    readonly ProgressBar bar = new() { Name = "SetupProgress", Dock = DockStyle.Fill, Maximum = 1000, Margin = new(0) };
    readonly Button action = new() { Name = "SetupAction", Text = "Cancel", Size = new(128, 36), Margin = new(0) };
    readonly Font bodyFont = new("Segoe UI", 11);
    readonly Font headingFont = new("Segoe UI", 18, FontStyle.Bold);
    readonly Icon setupIcon;
    readonly List<Font> fittedFonts = new();
    readonly CancellationTokenSource cancellation = new();
    readonly System.Windows.Forms.Timer progressTimer = new() { Interval = 50 };
    readonly object progressLock = new();
    readonly List<string> selectedFolders = new();
    readonly int[] attempts = new int[2];
    readonly Func<IWin32Window, bool, string?> chooseFolder;
    readonly Action<Action<ProgressState>, Func<bool, string?>, Action<string>, CancellationToken, IReadOnlyList<string>> runSetup;
    readonly string root;
    TaskCompletionSource<string?>? folderRequest;
    ProgressState? pendingProgress;
    string? scanError;
    bool selectingUpdate, complete;

    public SetupWindow(string root, string pack, List<string> sources, bool scanOnly, bool forcePacked, AssetManifest? profile=null)
        : this(root, (report, select, warn, token, extra) =>
            new Installer(root, pack, false, report, select, warn, token, forcePacked, profile).Run(sources.Concat(extra), scanOnly)) { }

    internal SetupWindow(string root,
        Action<Action<ProgressState>, Func<bool, string?>, Action<string>, CancellationToken, IReadOnlyList<string>> runSetup,
        Func<IWin32Window, bool, string?>? chooseFolder = null)
    {
        this.root = root;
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
        var layout = new TableLayoutPanel { Name = "SetupLayout", Dock = DockStyle.Fill, ColumnCount = 1, RowCount = 5, Padding = new(32), Margin = new(0) };
        layout.ColumnStyles.Add(new(SizeType.Percent, 100));
        layout.RowStyles.Add(new(SizeType.AutoSize));
        layout.RowStyles.Add(new(SizeType.AutoSize));
        layout.RowStyles.Add(new(SizeType.Percent, 100));
        layout.RowStyles.Add(new(SizeType.Absolute, 24));
        layout.RowStyles.Add(new(SizeType.AutoSize));
        var buttons = new TableLayoutPanel { Dock = DockStyle.Fill, AutoSize = true, ColumnCount = 2, RowCount = 1, Padding = new(0, 28, 0, 0), Margin = new(0) };
        buttons.ColumnStyles.Add(new(SizeType.Percent, 100));
        buttons.ColumnStyles.Add(new(SizeType.AutoSize));
        buttons.Controls.Add(action, 1, 0);
        var header = new TableLayoutPanel { Name = "SetupHeader", Dock = DockStyle.Fill, AutoSize = true, ColumnCount = 2, RowCount = 1, Margin = new(0, 0, 0, 26) };
        header.ColumnStyles.Add(new(SizeType.AutoSize));
        header.ColumnStyles.Add(new(SizeType.Percent, 100));
        header.Controls.Add(logo, 0, 0);
        header.Controls.Add(heading, 1, 0);
        layout.Controls.Add(header, 0, 0);
        layout.Controls.Add(stage, 0, 1);
        layout.Controls.Add(detail, 0, 2);
        layout.Controls.Add(bar, 0, 3);
        layout.Controls.Add(buttons, 0, 4);
        Controls.Add(layout);
        action.TabIndex = 0;
        AcceptButton = action;
        action.Click += (_, _) =>
        {
            if (folderRequest != null) OpenFolder();
            else CancelSetup();
        };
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
        if (keyData == Keys.Escape) { CancelSetup(); return true; }
        return base.ProcessCmdKey(ref msg, keyData);
    }

    void CancelSetup()
    {
        if (cancellation.IsCancellationRequested) return;
        cancellation.Cancel();
        action.Enabled = false;
        action.Text = "Cancelling…";
    }

    void OpenFolder()
    {
        if (folderRequest == null || cancellation.IsCancellationRequested) return;
        string? selected = chooseFolder(this, selectingUpdate);
        // Cancelling the picker leaves the setup screen ready for another choice.
        if (string.IsNullOrEmpty(selected)) return;
        selectedFolders.Add(selected);
        attempts[selectingUpdate ? 1 : 0]++;
        scanError = null;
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
        cancellation.Token.ThrowIfCancellationRequested();
        var request = new TaskCompletionSource<string?>(TaskCreationOptions.RunContinuationsAsynchronously);
        Invoke(() =>
        {
            lock (progressLock) pendingProgress = null;
            selectingUpdate = update;
            folderRequest = request;
            stage.Text = update ? UpdatePrompt : GamePrompt;
            detail.Text = scanError ?? (attempts[update ? 1 : 0] > 0
                ? "Some required files are still missing. Open another folder to continue."
                : "");
            bar.Style = ProgressBarStyle.Continuous;
            bar.Value = 0;
            action.Text = "Open Folder";
            action.Enabled = !cancellation.IsCancellationRequested;
        });
        return request.Task.WaitAsync(cancellation.Token).GetAwaiter().GetResult();
    }

    void Report(ProgressState progress)
    {
        lock (progressLock) pendingProgress = progress;
    }

    void FlushProgress()
    {
        ProgressState? progress;
        lock (progressLock) { progress = pendingProgress; pendingProgress = null; }
        if (progress == null || folderRequest != null || cancellation.IsCancellationRequested) return;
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
                    await Task.Run(() => runSetup(Report, SelectFolder, Warn, cancellation.Token, sources));
                    Result = 0;
                    break;
                }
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
