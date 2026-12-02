"""Short Linux setup checks: actual drawing, explicit selection, retry and cancel."""
from pathlib import Path
import json, os, queue, subprocess, sys, tempfile, threading

root=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/'Source/tools'))
from build_linux import game_icon_png
out=root/'Build/setup-linux-checks';out.mkdir(exist_ok=True)
icon=out/'icon.png';icon.write_bytes(game_icon_png(root/'Source/resources/catherine.ico'))
logo=root/'Source/resources/catherine-full-body-logo.png'
assembly=out/'art.s'
assembly.write_text('.section .rodata\n'+''.join(
    f'.globl {name}_start, {name}_end\n{name}_start:\n.incbin {json.dumps(str(path))}\n{name}_end:\n'
    for name,path in [('catherine_game_icon',icon),('catherine_setup_logo',logo)])+
    '.section .note.GNU-stack,"",@progbits\n')
source=out/'window.c'
source.write_text(r'''
#include <assert.h>
#include <fcntl.h>
#include <poll.h>
#include "asset_setup_window_linux.h"
static Uint32 key_event(Uint32 interval,void* data) {
    SDL_Event event={0};event.type=SDL_KEYDOWN;event.key.keysym.sym=(SDL_Keycode)(intptr_t)data;
    SDL_PushEvent(&event);return 0;
}
static void interaction(int cancel) {
    int events[2],controls[2];assert(!pipe(events));assert(!socketpair(AF_UNIX,SOCK_STREAM,0,controls));
    assert(fcntl(events[0],F_SETFL,O_NONBLOCK)>=0);
    pid_t child=fork();assert(child>=0);
    if(!child) {
        close(events[0]);close(controls[1]);signal(SIGINT,SIG_IGN);
        const char request[]="Q\t0\tSelect your extracted game files.\t\n";
        assert(write(events[1],request,sizeof(request)-1)==sizeof(request)-1);
        struct pollfd fd={controls[0],POLLIN,0};assert(poll(&fd,1,180)==0); // No automatic picker.
        char command[32];ssize_t count=read(controls[0],command,sizeof command);
        if(cancel){assert(count==0);_exit(2);}
        assert(count==7&&!memcmp(command,"select\n",7));
        const char progress[]="P\t50\tScanning game files…\tgame.bin\n";
        assert(write(events[1],progress,sizeof(progress)-1)==sizeof(progress)-1);usleep(80000);_exit(0);
    }
    close(events[1]);close(controls[0]);
    assert(SDL_AddTimer(300,key_event,(void*)(intptr_t)(cancel?SDLK_ESCAPE:SDLK_RETURN)));
    int status=0;assert(catherine_monitor_setup(child,events[0],controls[1],&status)==child);
    assert(WIFEXITED(status)&&WEXITSTATUS(status)==(cancel?2:0));
}
int main(int argc,char** argv) {
    assert(argc==2);SDL_SetHint(SDL_HINT_VIDEODRIVER,"dummy");assert(!SDL_Init(SDL_INIT_VIDEO|SDL_INIT_TIMER));
    SDL_Window* window=SDL_CreateWindow("Catherine Full Body Setup",0,0,SETUP_WIDTH,SETUP_HEIGHT,0);assert(window);
    cairo_surface_t* icon=catherine_game_icon_png();assert(cairo_surface_status(icon)==CAIRO_STATUS_SUCCESS);catherine_set_window_icon(window,icon);
    CatherineIconPng bytes={catherine_setup_logo_start,(uintptr_t)catherine_setup_logo_end-(uintptr_t)catherine_setup_logo_start};
    cairo_surface_t* logo=cairo_image_surface_create_from_png_stream(catherine_read_icon_png,&bytes);assert(cairo_surface_status(logo)==CAIRO_STATUS_SUCCESS);
    CatherineSetupProgress progress={0};
    char request[]="Q\t0\tSelect your extracted game files. The game version is detected automatically.\t";
    catherine_parse_setup_progress(request,&progress);assert(progress.waiting&&progress.percent==0);
    catherine_draw_setup(window,logo,&progress,0);assert(!SDL_SaveBMP(SDL_GetWindowSurface(window),argv[1]));
    char busy[]="P\t150\tScanning game files…\tA Unicode café folder/game.bin";
    catherine_parse_setup_progress(busy,&progress);assert(!progress.waiting&&progress.percent==100);
    catherine_draw_setup(window,logo,&progress,0);
    cairo_surface_destroy(logo);cairo_surface_destroy(icon);SDL_DestroyWindow(window);
    interaction(0);interaction(1);SDL_Quit();
    puts("PASS Linux setup drawing, real logo/icon, no automatic picker, Enter selection and Escape cancellation");
}
''')
libraries=subprocess.check_output(['pkg-config','--cflags','--libs','sdl2','cairo'],text=True).split()
exe=out/'window-check'
subprocess.run(['clang','-std=gnu17','-O1','-I'+str(root/'Source/platform'),str(source),str(assembly),*libraries,'-o',str(exe)],check=True)
subprocess.run([str(exe),str(out/'choose-files.bmp')],check=True,timeout=10,env=dict(os.environ,SDL_VIDEODRIVER='dummy'))

installer=root/'Build/asset-setup-linux/embedded/CatherineAssetSetup'
with tempfile.TemporaryDirectory(prefix='selection-',dir=out) as folder:
    base=Path(folder);data=base/'data';data.mkdir();empty=base/'extracted café';empty.mkdir();tools=base/'tools';tools.mkdir()
    marker=base/'picker-called'
    picker=tools/'kdialog'
    picker.write_text('#!/bin/sh\nif [ ! -e "$PICKER_MARKER" ]; then touch "$PICKER_MARKER"; exit 1; fi\nprintf "%s\\n" "$PICKER_SOURCE"\n');picker.chmod(0o755)
    env=dict(os.environ,PATH=str(tools)+os.pathsep+os.environ['PATH'],DISPLAY=':99',PICKER_MARKER=str(marker),PICKER_SOURCE=str(empty))
    process=subprocess.Popen([str(installer),'--root',str(data),'--native-progress'],env=env,stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=(base/'installer.log').open('w'),text=True)
    lines=queue.Queue()
    def read():
        for line in process.stdout:lines.put(line.rstrip('\n'))
    threading.Thread(target=read,daemon=True).start()
    def request():
        for unused in range(40):
            line=lines.get(timeout=10)
            if line.startswith('Q\t'):return line
        raise AssertionError('No folder request')
    try:
        first=request();assert 'game version is detected automatically' in first and not marker.exists(),first
        process.stdin.write('select\n');process.stdin.flush()
        second=request();assert marker.exists() and process.poll() is None,second
        process.stdin.write('select\n');process.stdin.flush()
        third=request();assert 'still missing' in third,third
        process.stdin.close();assert process.wait(timeout=10)==2
        assert not (data/'assets-errors.log').exists()
    finally:
        if process.poll() is None:process.terminate();process.wait(timeout=10)
print('PASS actual Linux installer waits for Select Folder, retains setup after picker cancel and explains missing files')
