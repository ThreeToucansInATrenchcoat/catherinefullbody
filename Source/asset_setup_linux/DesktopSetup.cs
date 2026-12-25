namespace Catherine.AssetSetup;

// The SDL window owns all pages. Only operating-system file pickers are external.
sealed class DesktopSetup
{
    readonly string root, pack;
    readonly LinuxSetupDialogs dialogs;
    readonly CancellationTokenSource cancellation;
    Task<string?>? input;
    string[] paths = new string[3] { "", "", "" };
    string error = "", updateNote = "";
    ContainerSource? container;
    SourceSearchResult? search;
    int page, selected;
    int languageBack;
    public DesktopSetup(string root, string pack, LinuxSetupDialogs dialogs, CancellationTokenSource cancellation)
    { this.root=root;this.pack=pack;this.dialogs=dialogs;this.cancellation=cancellation; }
    const string ContainerPrompt="Select your keys and base game (a .nup needs no keys):";
    static string Clean(string s)=>s.Replace('\t',' ').Replace('\r',' ').Replace('\n',' ');
    void View(int next, string message="", string notes="")
    {
        page=next;
        if(message.Length==0)message=next==1?ContainerPrompt:next==2?"Select your extracted game files. The game version is detected automatically.":"";
        int enabled=container?.Ready==true?15:3;
        if(container?.SupportsUpdate!=true)enabled&=~4;
        Console.WriteLine("V\t"+page+"\t"+enabled+"\t"+Clean(message)+"\t"+string.Join("\t",paths.Select(Clean))+"\t"+Clean(updateNote)+(page==7?"\t"+notes.Replace('\n','\u001e'):""));
        if(page==3&&search!=null)foreach(var c in search.Candidates)Console.WriteLine("L\t"+Clean(c.ToString()));
        Console.Out.Flush();
    }
    Task<string?> Pending()=>input??=Console.In.ReadLineAsync(cancellation.Token).AsTask();
    string Read(){var s=Pending().GetAwaiter().GetResult();input=null;if(s==null)throw new OperationCanceledException();return s;}
    void Report(ProgressState p)=>dialogs.Report(p);
    void Log(string text)=>File.AppendAllText(Path.Combine(root,"assets-setup.log"),text+"\n");
    void Failure(Exception e)
    {
        error=e.GetBaseException().Message;
        File.WriteAllText(Path.Combine(root,"assets-setup-report.txt"),e.ToString());
        View(4,error);
    }
    int Updates(string version,string updateRoot)
    {
        using var checkCancel=CancellationTokenSource.CreateLinkedTokenSource(cancellation.Token);
        using var updater=new GameUpdater(updateRoot,Path.Combine(updateRoot,"catherine"),Report,checkCancel.Token);
        var check=Task.Run(()=>updater.Check(version),checkCancel.Token);
        bool shown=false;
        while(!check.IsCompleted)
        {
            if(!shown&&Task.WhenAny(check,Task.Delay(1000,cancellation.Token)).GetAwaiter().GetResult()!=check){View(5,"Checking for updatesâ€¦");shown=true;}
            if(check.IsCompleted)break;
            var winner=Task.WhenAny(check,Pending()).GetAwaiter().GetResult();
            if(winner!=check){Read();checkCancel.Cancel();try{check.GetAwaiter().GetResult();}catch{}return 0;}
        }
        bool available;
        try{available=check.GetAwaiter().GetResult();}
        catch(Exception e)when(e is not OperationCanceledException||!cancellation.IsCancellationRequested)
        {
            View(6,"Could not check for updates. "+e.GetBaseException().Message);
            Task.WhenAny(Pending(),Task.Delay(2500,cancellation.Token)).GetAwaiter().GetResult();
            if(input?.IsCompleted==true)Read();return 0;
        }
        if(!available)return 0;
        View(7,$"Update to {updater.Version}? Skip hides this version until the next release.",updater.Notes);
        string decision=Read();
        if(decision=="skip-version"){
            try{updater.SkipVersion();}
            catch(Exception e)when(e is IOException or UnauthorizedAccessException){
                View(6,"Could not save your choice. This update may appear again.");Read();
            }
        }
        if(decision!="yes")return 0;
        View(8,"Downloading updateâ€¦");
        try{updater.DownloadAndApply(false);return 4;}
        catch(Exception e)when(e is not OperationCanceledException){View(6,"The update could not be installed. "+e.GetBaseException().Message);Read();return 0;}
    }
    public int Run(string? version,string updateRoot)
    {
        try
        {
            if(version!=null){int result=Updates(version,updateRoot);if(result!=0)return result;}
            if(File.Exists(pack)){new Installer(root,pack,true,Report,_=>null,Log,cancellation.Token,true,AssetManifest.Load(AssetProfiles.ManifestPath(root,pack))).EnsureShaders();return 0;}
            View(0,"What game files do you have?");
            while(true)
            {
                string command=Read();
                if (page==9 && command=="back") {
                    View(languageBack,languageBack==3?"Multiple valid folders have been found. Which one do you want to use?":"");
                    continue;
                }
                if(command=="back"){View(0,"What game files do you have?");continue;}
                if(command=="containers"){View(1,ContainerPrompt);continue;}
                if(command=="folders"){View(2,"Select your extracted game files. The game version is detected automatically.");continue;}
                if(command=="log"){System.Diagnostics.Process.Start(new System.Diagnostics.ProcessStartInfo("xdg-open"){ArgumentList={Path.Combine(root,"assets-setup-report.txt")},UseShellExecute=false});continue;}
                try
                {
                    if(command.StartsWith("browse")||command.StartsWith("path"))
                    {
                        int separator=command.IndexOf('\t');
                        bool typed=command.StartsWith("path");int row=int.Parse(typed?command[4..separator]:command[6..]);if(row<0||row>2||row==2&&container?.SupportsUpdate!=true)continue;
                        string? path=typed?command[(separator+1)..]:dialogs.PickFile(row==0?$"Select {KeyFileNames.Primary}":row==1?"Select your base game NUP, NSP or XCI":"Select the optional update NUP or NSP");
                        if(path==null){View(1,error);continue;}
                        View(8,"Checking selected fileâ€¦");
                        try
                        {
                            if(row==0){container?.Dispose();container=null;paths=new[]{path,"",""};updateNote="";container=new ContainerSource(root,path);}
                            else if(row==1){paths[1]=path;paths[2]="";updateNote="";container??=new ContainerSource(root,path.EndsWith(".nup",StringComparison.OrdinalIgnoreCase)?"":paths[0]);container.ScanGame(path,cancellation.Token);}
                            else{paths[2]=path;container!.ScanUpdate(path,cancellation.Token);updateNote="";}
                            error="";
                        }
                        catch(Exception e)when(e is not OperationCanceledException)
                        {
                            if(row==2)updateNote=e is NupUpdateRequiredException ? e.Message : "This is the wrong update, if you click install now it will be ignored.";
                            else{error=e.GetBaseException().Message;if(row==1){container?.Dispose();container=null;paths[1]=paths[2]="";}}
                        }
                        View(1,error);continue;
                    }
                    if(command=="select")
                    {
                        string? folder=dialogs.PickDirectory();if(folder==null){View(2);continue;}
                        View(8,"Looking for game foldersâ€¦");
                        var roots=SourceDiscovery.FindRoots(folder,Report,cancellation.Token);
                        search=SourceDiscovery.CheckCandidates(root,roots.Count==0?new[]{SourceDiscovery.Normalize(folder)}:roots,Report,cancellation.Token,verifyContents:false);
                        if(search.Candidates.Count==0)throw new IOException(string.Join("\n\n",search.Problems));
                        selected=0;
                        if(search.Candidates.Count>1){View(3,"Multiple valid folders have been found. Which one do you want to use?");continue;}
                        command="choose0";
                    }
                    if(command.StartsWith("choose")&&search!=null)
                    {
                        selected=int.Parse(command[6..]);if(selected<0||selected>=search.Candidates.Count)continue;
                        languageBack=search.Candidates.Count>1?3:2;
                    }
                    else if (command=="install" && page==1 && container?.Ready==true) languageBack=1;
                    else if (page!=9 || !command.StartsWith("finish")) continue;

                    int mask=0;
                    if (page==9) {
                        if (!int.TryParse(command[6..],out mask) || mask<0 || mask>=1024) continue;
                    } else if (LanguageBundle.Prepare(updateRoot,cancellation.Token)) {
                        View(9,"Optional languages");
                        continue;
                    }
                    View(8,"Installing game files…");
                    if (languageBack==1)
                        new Installer(root,pack,true,Report,_=>null,Log,cancellation.Token,true,container!.Profile).RunContainer(container);
                    else {
                        var choice=search!.Candidates[selected];
                        new Installer(root,pack,true,Report,_=>null,Log,cancellation.Token,true,AssetManifest.Load(Path.Combine(root,AssetProfiles.Manifest(choice.Locale)))).RunExtracted(choice.Folder);
                    }
                    LanguageBundle.Apply(updateRoot,root,mask,cancellation.Token);
                    return 0;
                }
                catch(Exception e)when(e is not OperationCanceledException){Failure(e);}
            }
        }
        finally{container?.Dispose();}
    }
}
