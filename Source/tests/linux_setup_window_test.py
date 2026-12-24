"""Short Linux setup checks: actual drawing, explicit selection, retry and cancel."""
from pathlib import Path
import json, os, queue, subprocess, sys, tempfile, threading

root=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/'Source/tools'))
from build_linux import game_icon_png
out=(root/'Build/setup-linux-checks').resolve();out.mkdir(exist_ok=True)
icon=out/'icon.png';icon.write_bytes(game_icon_png(root/'Source/resources/catherine.ico'))
logo=root/'Source/resources/catherine-full-body-logo.png'
assembly=out/'art.s'
assembly.write_text('.section .rodata\n'+''.join(
    f'.globl {name}_start, {name}_end\n{name}_start:\n.incbin {json.dumps(str(path))}\n{name}_end:\n'
    for name,path in [('catherine_game_icon',icon),('catherine_setup_logo',logo),('catherine_setup_paper',root/'Source/resources/setup-paper.png'),('catherine_setup_brush',root/'Source/resources/setup-brush.png')])+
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
        const char progress[]="P\t50\tScanning game filesâ€¦\tgame.bin\n";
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
    CatherineIconPng paper={catherine_setup_paper_start,(uintptr_t)catherine_setup_paper_end-(uintptr_t)catherine_setup_paper_start};
    CatherineIconPng brush={catherine_setup_brush_start,(uintptr_t)catherine_setup_brush_end-(uintptr_t)catherine_setup_brush_start};
    setup_paper=cairo_image_surface_create_from_png_stream(catherine_read_icon_png,&paper);setup_brush=cairo_image_surface_create_from_png_stream(catherine_read_icon_png,&brush);
    char choice[]="V\t0\t1\tWhat game files do you have?\t\t\t\t";
    catherine_parse_setup_progress(choice,&progress);assert(progress.page==0);
    assert(!strcmp(setup_command(&progress,200,280,1,0,0),"containers"));
    assert(!strcmp(setup_command(&progress,600,280,1,0,0),"folders"));
    catherine_draw_setup(window,logo,&progress,0);assert(!SDL_SaveBMP(SDL_GetWindowSurface(window),argv[1]));
    char languages[]="V\t9\t1\tOptional languages\t\t\t\t";
    catherine_parse_setup_progress(languages,&progress);
    assert(!strcmp(setup_command(&progress,780,475,1,0,0),"finish0"));
    for(int i=0;i<setup_language_count;i++)
        assert(!setup_command(&progress,60+420*(i%2),230+43*(i/2),1,0,0));
    assert(!strcmp(setup_command(&progress,780,475,1,0,0),"finish1023"));
    catherine_draw_setup(window,logo,&progress,0);
    char form[]="V\t1\t3\tSelect your keys and base game (a .nup needs no keys):\tkeys\t\t\t";
    catherine_parse_setup_progress(form,&progress);assert(progress.enabled==3);
    assert(!strcmp(setup_command(&progress,780,305,1,0,0),"browse1"));
    assert(setup_command(&progress,780,375,1,0,0)==NULL);
    assert(setup_command(&progress,780,475,1,0,0)==NULL);
    char check[]="V\t5\t1\tChecking for updates…\t\t\t\t";
    catherine_parse_setup_progress(check,&progress);assert(!strcmp(setup_command(&progress,780,475,1,0,0),"skip"));
    char offer[]="V\t7\t1\tUpdate?\t\t\t\t\tChanges\036one\036two\036three\036four\036five\036six\036seven\036eight\036nine\036ten\036eleven";
    catherine_parse_setup_progress(offer,&progress);
    catherine_draw_setup(window,logo,&progress,0);
    assert(progress.lines==12&&progress.top==0);
    setup_command(&progress,0,0,0,0,-10);assert(progress.top==2);
    catherine_draw_setup(window,logo,&progress,0);
    assert(!strcmp(setup_command(&progress,615,475,1,0,0),"yes"));
    assert(!strcmp(setup_command(&progress,785,475,1,0,0),"skip-version"));
    assert(!strcmp(setup_command(&progress,785,475,0,1,0),"no"));
    assert(!setup_command(&progress,700,475,1,0,0));
    char busy[]="P\t150\tScanning game filesâ€¦\tA Unicode cafÃ© folder/game.bin";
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

print('PASS native Linux setup renderer and protocol interaction')

subprocess.run([sys.executable,str(root/'Source/tests/linux_desktop_protocol_test.py')],check=True)
subprocess.run([sys.executable,str(root/'Source/tests/nup_setup_test.py')],check=True)
