using LibHac.Common;
using LibHac.Common.Keys;

namespace Catherine.AssetSetup;

sealed partial class SetupWindow
{
    bool useInstallWizard, installMethodChosen;
    readonly MethodChoicePanel methodChoices = new() { Dock = DockStyle.Fill, Visible = false };
    readonly TableLayoutPanel containerInputs = new() { Dock = DockStyle.Fill, ColumnCount = 3, RowCount = 3, Visible = false };
    readonly TextBox[] containerPaths = Enumerable.Range(0,3).Select(i => new TextBox { Name = "ContainerPath" + i, ReadOnly = true, Dock = DockStyle.Fill }).ToArray();
    readonly Button[] containerBrowse = Enumerable.Range(0,3).Select(i => new Button { Name = "ContainerBrowse" + i, Text = "Browse…", AutoSize = true, Dock = DockStyle.Top }).ToArray();
    readonly Label[] containerLabels = Enumerable.Range(0,3).Select(i => new Label { AutoSize=true, Dock=DockStyle.Top, Margin=new(0,6,8,0) }).ToArray();
    ContainerSource? containerSource;
    Task? containerOperation;
    Action<ContainerSource>? installContainer;
    bool containerInstalled;
    sealed class ContainerInstalledException:Exception { }
    internal void EnableInstallWizard() { useInstallWizard=true; ClientSize=LogicalToDeviceUnits(new Size(900,570)); }
    internal Func<int,string?>? ChooseContainerFile;
    internal void SetContainerInstall(Action<ContainerSource> install) => installContainer=install;

    void InitializeInstallWizard(Panel content)
    {
        var encrypted = new CatherineChoiceButton { Name = "ChooseContainers", Text = "XCI / NSPs", Description = "Requires key files.\nYou must supply your own keys.", TabIndex = 0 };
        var decrypted = new CatherineChoiceButton { Name = "ChooseDecrypted", Text = "Decrypted Files", Description = "Files must already be decrypted\nusing another tool.", Folder = true, TabIndex = 1 };
        methodChoices.Controls.AddRange(new Control[] { encrypted, decrypted });
        encrypted.Click += (_,_) => ShowContainers();
        decrypted.Click += (_,_) => { installMethodChosen = true; ShowSelection(); };
        containerInputs.ColumnStyles.Add(new(SizeType.Absolute, 150));
        containerInputs.ColumnStyles.Add(new(SizeType.Percent, 100));
        containerInputs.ColumnStyles.Add(new(SizeType.AutoSize));
        string[] labels = { $"1. Keys ({KeyFileNames.Primary})", "2. Base game", "3. Update NSP" };
        for(int i=0;i<3;i++)
        {
            int index=i;
            containerInputs.RowStyles.Add(new(SizeType.Percent, 33.33f));
            containerLabels[i].Text=labels[i];containerInputs.Controls.Add(containerLabels[i],0,i);
            containerInputs.Controls.Add(containerPaths[i],1,i);
            containerInputs.Controls.Add(containerBrowse[i],2,i);
            containerBrowse[i].Click += async (_,_) => await BrowseContainer(index);
        }
        content.Controls.Add(methodChoices); content.Controls.Add(containerInputs);
        FormClosed += (_,_) =>
        {
            containerSource?.Dispose();
        };
    }

    void HideInstallWizard()
    {
        methodChoices.Visible=containerInputs.Visible=false;
        stage.ForeColor=SystemColors.ControlText; stage.TextAlign=ContentAlignment.MiddleLeft;
    }

    void ShowMethods()
    {
        HideInstallWizard(); page=Page.Method; installMethodChosen=false;
        detail.Visible=candidates.Visible=problems.Visible=bar.Visible=log.Visible=back.Visible=action.Visible=false;
        stage.Text="What game files do you have?";
        stage.TextAlign=ContentAlignment.MiddleCenter;
        methodChoices.Visible=true; methodChoices.BringToFront();
        AcceptButton=null;
    }

    void ShowContainers(string? error=null)
    {
        HideInstallWizard(); page=Page.Containers;
        detail.Visible=candidates.Visible=problems.Visible=bar.Visible=log.Visible=false;
        containerInputs.Visible=back.Visible=action.Visible=true; containerInputs.BringToFront();
        stage.Text=error==null ? "Select your keys and base game. Western updates 1.0.1 and 1.0.1a are optional." : "Error: "+error;
        stage.ForeColor=error==null ? SystemColors.ControlText : Color.Red;
        stage.TextAlign=error==null ? ContentAlignment.MiddleLeft : ContentAlignment.MiddleCenter;
        containerBrowse[0].Enabled=true;
        containerBrowse[1].Enabled=containerSource!=null;
        containerBrowse[2].Enabled=containerSource?.SupportsUpdate==true;
        for(int i=0;i<3;i++)containerLabels[i].Enabled=containerPaths[i].Enabled=containerBrowse[i].Enabled;
        action.Text="Install"; action.Enabled=containerSource?.Ready==true;
        back.Enabled=true; AcceptButton=action;
    }

    async Task BrowseContainer(int index)
    {
        using var dialog=new OpenFileDialog {
            Title=index==0?$"Select your {KeyFileNames.Primary} file":index==1?"Select your Catherine Full Body base game":"Select Western update 1.0.1 or 1.0.1a",
            Filter=index==0?"Key files (*.keys)|*.keys|All files (*.*)|*.*":index==1?"Game containers (*.nsp;*.xci)|*.nsp;*.xci":"Update NSP (*.nsp)|*.nsp",
            CheckFileExists=true
        };
        string? selected=ChooseContainerFile!=null ? ChooseContainerFile(index) : dialog.ShowDialog(this)==DialogResult.OK ? dialog.FileName : null;
        if(selected==null)return;
        discovering=true; back.Enabled=false; action.Enabled=false;
        foreach(var button in containerBrowse)button.Enabled=false;
        stage.ForeColor=SystemColors.ControlText; stage.Text="Scanning selected file…";
        try
        {
            if(index==0)
            {
                containerSource?.Dispose(); containerSource=null;
                containerPaths[1].Text=containerPaths[2].Text="";
                var operation=Task.Run(()=>new ContainerSource(root,selected),cancelToken);containerOperation=operation;
                containerSource=await operation;
            }
            else if(index==1)
            {
                containerPaths[1].Text=containerPaths[2].Text="";
                containerOperation=Task.Run(()=>containerSource!.ScanGame(selected,cancelToken),cancelToken);await containerOperation;
            }
            else
            {
                containerPaths[2].Text="";
                containerOperation=Task.Run(()=>containerSource!.ScanUpdate(selected,cancelToken),cancelToken);await containerOperation;
            }
            cancelToken.ThrowIfCancellationRequested();containerPaths[index].Text=selected;
            ShowContainers();
        }
        catch(OperationCanceledException) { }
        catch(Exception error)
        {
            if(cancelToken.IsCancellationRequested)return;
            // Library exceptions may contain key data: only fixed, actionable text reaches UI/logs.
            bool keyError=error is MissingKeyException or InvalidDataException || error is not IOException && error is not UnauthorizedAccessException;
            if(index==0 || keyError)
            {
                containerSource?.Dispose(); containerSource=null;
                foreach(var path in containerPaths)path.Text="";
            }
            ShowContainers(keyError ? "The supplied keys could not decrypt this file, or the container is damaged. Select your keys again and check the game dump." : error.Message);
        }
        finally { discovering=false; }
    }

    async Task ImportContainer()
    {
        if(containerSource?.Ready!=true || folderRequest==null||installContainer==null)return;
        discovering=true; back.Enabled=false; action.Enabled=false;
        foreach(var button in containerBrowse)button.Enabled=false;
        HideInstallWizard();page=Page.Progress;back.Visible=false;
        detail.Visible=bar.Visible=action.Visible=true;action.Text="Cancel";action.Enabled=true;
        stage.Text="Building assets.pak directly from your game files…";
        try
        {
            containerOperation=Task.Run(()=>installContainer(containerSource),cancelToken);await containerOperation;
            cancelToken.ThrowIfCancellationRequested();
            containerInstalled=true;var request=folderRequest;folderRequest=null;request.TrySetResult(null);
        }
        catch(OperationCanceledException) { }
        catch(Exception error)
        {
            if(cancelToken.IsCancellationRequested)return;
            ShowContainers(error is IOException ? error.Message : "Could not build the package. Check your keys, game/update files, and available disk space.");
        }
        finally { discovering=false; }
    }
}
