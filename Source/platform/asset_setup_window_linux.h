#include "setup_languages.h"
#pragma once
#include "window_icon_linux.h"
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

// Themed Linux desktop pages, driven by the shared installer backend.
enum { SETUP_WIDTH = 900, SETUP_HEIGHT = 530 };
enum { NOTES_VISIBLE = 10 };
static const char setup_container_prompt[] = "Select your keys and base game (a .nup needs no keys):";
static const char setup_game_prompt[] = "Select your extracted game files. The game version is detected automatically.";
typedef struct {
    char stage[560], detail[1024];
    int percent, waiting, picker_open, hovered;
    int page, enabled, selection, count;
    char notes[32768];
    unsigned short starts[10032];
    int lines, top, skip_selected, language_mask, language_focus;
    char paths[3][4096], note[512], choices[64][4096];
} CatherineSetupProgress;

static void catherine_setup_copy(char *out, size_t capacity, const char *text) {
    size_t count = strlen(text);
    if (count >= capacity) {
        count = capacity - 1;
        while (count && ((unsigned char)text[count] & 0xc0) == 0x80) --count;
    }
    memcpy(out, text, count);out[count] = 0;
}
static void catherine_setup_font(cairo_t *cr, double size, cairo_font_weight_t weight) {
    cairo_select_font_face(cr, "Segoe UI", CAIRO_FONT_SLANT_NORMAL, weight);
    cairo_set_font_size(cr, size);
}
static void catherine_setup_text(cairo_t *cr, const char *text, double x, double y, double size,
                                 cairo_font_weight_t weight) {
    catherine_setup_font(cr, size, weight);cairo_move_to(cr, x, y);cairo_show_text(cr, text);
}
static size_t setup_line(cairo_t *cr,const char *text,double width,char buffer[1024]) {
        size_t last_space = 0, count = 0;
        while (text[count] && text[count] != '\n' && count < 1024 - 5) {
            size_t end = count + 1;
            while (text[end] && ((unsigned char)text[end] & 0xc0) == 0x80) ++end;
            if (end >= 1024) break;
            memcpy(buffer, text, end);buffer[end] = 0;
            cairo_text_extents_t extents;cairo_text_extents(cr, buffer, &extents);
            if (extents.x_advance > width && count) { if (last_space) count = last_space;break; }
            if (text[count] == ' ') last_space = count;
            count = end;
        }
        return count;
}
static void setup_notes(cairo_t *cr,CatherineSetupProgress *p) {
    catherine_setup_font(cr,14.67,CAIRO_FONT_WEIGHT_NORMAL);
    char line[1024];
    if(!p->lines){
        const char *at=p->notes;
        while(*at && p->lines<10031){
            p->starts[p->lines++]=(unsigned short)(at-p->notes);
            at+=setup_line(cr,at,778,line);
            while(*at==' ')++at;
            if(*at=='\n')++at;
        }
        p->starts[p->lines]=(unsigned short)(at-p->notes);
    }
    cairo_set_source_rgba(cr,1,1,1,.83);cairo_rectangle(cr,40,198,820,235);cairo_fill(cr);
    cairo_set_source_rgb(cr,.12,.08,.10);
    for(int i=0;i<NOTES_VISIBLE && p->top+i<p->lines;i++){
        int n=p->top+i;
        const char *start=p->notes+p->starts[n];
        size_t len=p->starts[n+1]-p->starts[n];
        while(len&&(start[len-1]==' '||start[len-1]=='\n'))--len;
        line[0]=0;
        if(len<sizeof line){memcpy(line,start,len);line[len]=0;}
        cairo_move_to(cr,54,222+i*21);cairo_show_text(cr,line);
    }
    if(p->lines>NOTES_VISIBLE){
        double height=SDL_max(20.,215.*NOTES_VISIBLE/p->lines);
        cairo_set_source_rgb(cr,.88,.84,.85);cairo_rectangle(cr,844,208,6,215);cairo_fill(cr);
        cairo_set_source_rgb(cr,.92,.05,.38);
        cairo_rectangle(cr,844,208+(215-height)*p->top/(p->lines-NOTES_VISIBLE),6,height);cairo_fill(cr);
    }
}
static void catherine_setup_wrapped(cairo_t *cr, const char *text, double x, double y, double width) {
    catherine_setup_font(cr, 14.67, CAIRO_FONT_WEIGHT_NORMAL);
    for (int line = 0; *text && line < 2; ++line) {
        char buffer[1024];size_t count=setup_line(cr,text,width,buffer);
        if (!count) break;
        memcpy(buffer, text, count);buffer[count] = 0;
        cairo_move_to(cr, x, y + line * 21);cairo_show_text(cr, buffer);
        text += count;while (*text == ' ' || *text == '\n') ++text;
    }
}
extern const unsigned char catherine_setup_paper_start[],catherine_setup_paper_end[];
extern const unsigned char catherine_setup_brush_start[],catherine_setup_brush_end[];
static cairo_surface_t *setup_paper,*setup_brush;
static void setup_art(cairo_t* cr,cairo_surface_t* art,double x,double y,double w,double h,int tint) {
    if(!art||cairo_surface_status(art)!=CAIRO_STATUS_SUCCESS)return;
    cairo_save(cr);cairo_translate(cr,x,y);cairo_scale(cr,w/cairo_image_surface_get_width(art),h/cairo_image_surface_get_height(art));
    if(tint>=0){cairo_set_source_rgb(cr,tint?.98:.52,tint?.02:.52,tint?.43:.52);cairo_mask_surface(cr,art,0,0);}
    else{cairo_set_source_surface(cr,art,0,0);cairo_paint(cr);}cairo_restore(cr);
}
static void setup_button(cairo_t*cr,const char*label,int x,int y,int w,int active) {
    cairo_set_source_rgb(cr,1,1,1);cairo_rectangle(cr,x,y,w,42);cairo_fill_preserve(cr);
    cairo_set_source_rgb(cr,active?.65:.82,active?.15:.82,active?.4:.82);cairo_stroke(cr);
    cairo_set_source_rgb(cr,active?0:.6,active?0:.6,active?0:.6);
    catherine_setup_text(cr,label,x+18,y+27,17,CAIRO_FONT_WEIGHT_NORMAL);
}
static void catherine_draw_setup(SDL_Window *window,cairo_surface_t* logo,CatherineSetupProgress*p,int cancelling) {
    SDL_Surface*target=SDL_GetWindowSurface(window);if(!target)return;
    cairo_surface_t*image=cairo_image_surface_create(CAIRO_FORMAT_RGB24,target->w,target->h);cairo_t*cr=cairo_create(image);
    cairo_scale(cr,target->w/(double)SETUP_WIDTH,target->h/(double)SETUP_HEIGHT);
    cairo_set_source_rgb(cr,.98,.96,.93);cairo_paint(cr);setup_art(cr,setup_paper,0,0,900,530,-1);
    setup_art(cr,logo,44,42,110,80,-1);cairo_set_source_rgb(cr,0,0,0);
    catherine_setup_text(cr,p->page==7?"Catherine Full Body Update":"Catherine Full Body Setup",190,95,29,CAIRO_FONT_WEIGHT_BOLD);
    if(p->page==1&&p->stage[0]&&strcmp(p->stage,setup_container_prompt))cairo_set_source_rgb(cr,.8,0,.1);
    catherine_setup_wrapped(cr,cancelling?"Cancelling setupâ€¦":p->page==1&&!p->stage[0]?setup_container_prompt:p->stage,40,170,820);
    if(p->page==0) {
        setup_art(cr,setup_brush,40,240,390,95,p->hovered==1);setup_art(cr,setup_brush,470,240,390,95,p->hovered==2);
        cairo_set_source_rgb(cr,1,1,1);catherine_setup_text(cr,"NUP / XCI / NSPs",110,296,25,CAIRO_FONT_WEIGHT_BOLD);
        catherine_setup_text(cr,"Decrypted Files",555,296,25,CAIRO_FONT_WEIGHT_BOLD);
        cairo_set_source_rgb(cr,.2,.1,.15);catherine_setup_wrapped(cr,"XCI / NSPs require keys, supplied by you.",65,375,350);
        catherine_setup_wrapped(cr,"Files must already be decrypted.",490,375,350);
    }else if(p->page==9) {
        cairo_set_source_rgb(cr,.72,0,.29);
        catherine_setup_text(cr,"(Note: AI Translations, may be mistakes)",460,170,16,CAIRO_FONT_WEIGHT_BOLD);
        cairo_set_source_rgb(cr,.12,.08,.1);
        catherine_setup_text(cr,"Select the extra text languages you want to install.",40,201,17,CAIRO_FONT_WEIGHT_NORMAL);
        int kept=0;
        for(int i=0;i<setup_language_count;i++){
            int x=40+420*(i%2),y=216+43*(i/2),checked=p->language_mask&(1<<i);
            cairo_set_source_rgb(cr,.76,0,.31);
            if(i==p->language_focus){cairo_rectangle(cr,x,y,400,39);cairo_stroke(cr);}
            cairo_rectangle(cr,x+10,y+9,20,20);
            if(checked){
                kept++;cairo_fill(cr);cairo_set_source_rgb(cr,1,1,1);
                cairo_move_to(cr,x+14,y+19);cairo_line_to(cr,x+18,y+24);cairo_line_to(cr,x+26,y+14);cairo_stroke(cr);
            }else cairo_stroke(cr);
            cairo_set_source_rgb(cr,.12,.08,.1);
            catherine_setup_text(cr,setup_languages[i].label,x+42,y+26,17,CAIRO_FONT_WEIGHT_NORMAL);
        }
        char summary[80];snprintf(summary,sizeof summary,"%d selected",kept);
        catherine_setup_text(cr,summary,40,460,16,CAIRO_FONT_WEIGHT_BOLD);
        catherine_setup_wrapped(cr,"Setup extracts selected packs and keeps Catherine-Languages.zip.",40,482,460);
        setup_button(cr,"Back",540,455,150,1);setup_button(cr,"Install",710,455,150,1);
        if(p->language_focus>=setup_language_count){
            cairo_set_source_rgb(cr,.76,0,.31);cairo_rectangle(cr,p->language_focus==setup_language_count?540:710,495,150,2);cairo_fill(cr);
        }
    }else if(p->page==1) {
        for(int i=0;i<3;i++) {
            if(i==2&&!(p->enabled&4))continue;
            int y=215+i*70;int active=p->enabled&(1<<i);
            cairo_set_source_rgb(cr,active?0:.6,active?0:.6,active?0:.6);
            catherine_setup_text(cr,i==0?"1. Keys":i==1?"2. Base game":"3. Update",40,y+27,17,CAIRO_FONT_WEIGHT_NORMAL);
            cairo_set_source_rgb(cr,1,1,1);cairo_rectangle(cr,205,y,490,42);cairo_fill_preserve(cr);cairo_set_source_rgb(cr,.6,.6,.6);cairo_stroke(cr);
            cairo_save(cr);cairo_rectangle(cr,215,y,470,42);cairo_clip(cr);cairo_set_source_rgb(cr,0,0,0);catherine_setup_text(cr,p->paths[i],215,y+27,15,CAIRO_FONT_WEIGHT_NORMAL);cairo_restore(cr);
            setup_button(cr,"Browseâ€¦",710,y,150,active);
        }
        if(p->enabled&4){cairo_set_source_rgb(cr,p->note[0]?.85:0,0,0);catherine_setup_wrapped(cr,p->note[0]?p->note:"This is optional, The game will work without it",205,416,655);}
        setup_button(cr,"Back",540,455,150,1);setup_button(cr,"Next",710,455,150,p->enabled&8);
    }else if(p->page==3) {
        for(int i=0;i<4&&i+p->selection<p->count;i++) {
            int n=i+p->selection;cairo_set_source_rgb(cr,i==0?1:.95,i==0?.02:.93,i==0?.45:.9);cairo_rectangle(cr,40,215+i*47,820,42);cairo_fill(cr);
            cairo_save(cr);cairo_rectangle(cr,48,215+i*47,804,42);cairo_clip(cr);cairo_set_source_rgb(cr,i==0?1:0,i==0?1:0,i==0?1:0);catherine_setup_text(cr,p->choices[n],48,243+i*47,15,CAIRO_FONT_WEIGHT_NORMAL);cairo_restore(cr);
        }
        setup_button(cr,"Back",540,455,150,1);setup_button(cr,"Choose",710,455,150,1);
    }else if(p->page==2||p->waiting==1){setup_button(cr,"Back",540,455,150,1);setup_button(cr,"Open Folder",710,455,150,1);}
    else if(p->page==4){cairo_set_source_rgb(cr,.8,0,.1);catherine_setup_wrapped(cr,"The selected files are incomplete or could not be read.",40,215,820);setup_button(cr,"Open Full Log",540,455,150,1);setup_button(cr,"Back",710,455,150,1);}
    else if(p->page==7||p->waiting==2){setup_notes(cr,p);
        setup_button(cr,"Yes",540,455,150,1);setup_button(cr,"Skip",710,455,150,1);
        cairo_set_source_rgb(cr,.92,.05,.38);cairo_rectangle(cr,p->skip_selected?710:540,495,150,2);cairo_fill(cr);}
    else {
        cairo_set_source_rgb(cr,0,0,0);catherine_setup_wrapped(cr,p->detail,40,240,820);
        if(p->page!=5&&p->page!=6){cairo_set_source_rgb(cr,.8,.8,.8);cairo_rectangle(cr,40,350,820,24);cairo_fill(cr);cairo_set_source_rgb(cr,1,.02,.45);double f=p->percent<0?.2:p->percent/100.0;cairo_rectangle(cr,40,350,820*f,24);cairo_fill(cr);}
        setup_button(cr,p->page==5?"Skip":p->page==6?"Play Now":"Cancel",710,455,150,1);
    }
    cairo_destroy(cr);cairo_surface_flush(image);
    if(!SDL_LockSurface(target)){SDL_ConvertPixels(target->w,target->h,SDL_PIXELFORMAT_RGB888,cairo_image_surface_get_data(image),cairo_image_surface_get_stride(image),target->format->format,target->pixels,target->pitch);SDL_UnlockSurface(target);SDL_UpdateWindowSurface(window);}
    cairo_surface_destroy(image);
}
static const char* setup_command(CatherineSetupProgress*p,int x,int y,int activate,int back,int wheel) {
    static char choice[32];
    if(p->picker_open)return NULL;
    if(p->page==3&&wheel){int n=p->selection-wheel;if(n<0)n=0;if(n>=p->count)n=p->count-1;p->selection=n;}
    if(p->page==7&&wheel)p->top=SDL_clamp(p->top-wheel,0,SDL_max(0,p->lines-NOTES_VISIBLE));
    if(back)return p->page==7?"no":p->page==5||p->page==6?"skip":p->page==8?"cancel":"back";
    if(p->page==9&&activate){
        if(y>=216&&y<431&&x>=40&&x<860&&(x-40)%420<400){
            int i=((y-216)/43)*2+(x-40)/420;
            p->language_focus=i;p->language_mask^=1<<i;
            return NULL;
        }
        if(y>=455&&y<=497&&x>=710&&x<=860){snprintf(choice,sizeof choice,"finish%d",p->language_mask);return choice;}
    }
    if(p->page==0){p->hovered=(y>=240&&y<=335)?(x>=40&&x<430?1:x>=470&&x<860?2:0):0;if(activate)return p->hovered==1?"containers":p->hovered==2?"folders":NULL;}
    if(!activate)return NULL;
    if(p->page==1){for(int i=0;i<3;i++)if(x>=710&&y>=215+i*70&&y<=257+i*70&&(p->enabled&(1<<i))){snprintf(choice,sizeof choice,"browse%d",i);return choice;}if(y>=455&&y<=497&&x>=710&&x<=860&&(p->enabled&8))return "install";}
    if(p->page==3){if(y>=215&&y<403){int n=p->selection+(y-215)/47;if(n<p->count)p->selection=n;return NULL;}if(y>=455&&y<=497&&x>=710&&x<=860){snprintf(choice,sizeof choice,"choose%d",p->selection);return choice;}}
    if(y>=455&&y<=497){if(p->page==4)return x>=710?"back":x>=540?"log":NULL;if(p->page==7||p->waiting==2)return x>=540&&x<=690?"yes":x>=710&&x<=860?"skip-version":NULL;if(x>=710)return p->page==2||p->waiting==1?"select":p->page==5||p->page==6?"skip":p->page==8?"cancel":NULL;if(x>=540)return "back";}
    return NULL;
}
static void catherine_parse_setup_progress(char *line, CatherineSetupProgress *progress) {
    if(line[0]=='L'&&line[1]=='\t'){if(progress->count<64)catherine_setup_copy(progress->choices[progress->count++],4096,line+2);return;}
    if(line[0]=='V'&&line[1]=='\t'){
        char*fields[8]={0};char*at=line+2;
        for(int i=0;i<8;i++){fields[i]=at;char*end=strchr(at,'\t');if(!end)break;*end=0;at=end+1;}
        if(!fields[2])return;progress->page=atoi(fields[0]);progress->enabled=atoi(fields[1]);progress->count=progress->selection=0;progress->waiting=0;progress->picker_open=0;
        catherine_setup_copy(progress->stage,sizeof progress->stage,fields[2]);
        for(int i=0;i<3;i++)catherine_setup_copy(progress->paths[i],4096,fields[3+i]?fields[3+i]:"");
        if(progress->page==7){
            progress->lines=progress->top=progress->skip_selected=0;
            catherine_setup_copy(progress->notes,sizeof progress->notes,fields[7]?fields[7]:"");
            for(char *q=progress->notes;*q;q++)if(*q==30)*q='\n';
        }
        catherine_setup_copy(progress->note,sizeof progress->note,fields[6]?fields[6]:"");return;
    }
    if ((line[0] != 'P' && line[0] != 'Q' && line[0] != 'U') || line[1] != '\t') return;
    int waiting = line[0] == 'U'?2:line[0] == 'Q';char *number = line+2;
    char *stage = strchr(number, '\t');if (!stage) return;*stage++ = 0;
    char *detail = strchr(stage, '\t');if (!detail) return;*detail++ = 0;
    int value = atoi(number);progress->percent = waiting?0:value<0?-1:value<=100?value:100;
    progress->page=8;progress->waiting = waiting;progress->picker_open = 0;
    catherine_setup_copy(progress->stage, sizeof progress->stage, stage);
    catherine_setup_copy(progress->detail, sizeof progress->detail, detail);
}
static pid_t catherine_monitor_setup(pid_t child, int fd, int command_fd, int *status) {
    SDL_Window *window = NULL;cairo_surface_t *icon = NULL, *logo = NULL;
    catherine_linux_video_driver();int video = !SDL_InitSubSystem(SDL_INIT_VIDEO);
    if (video) {
        SDL_Rect available = {0,0,1280,720};SDL_GetDisplayUsableBounds(0, &available);
        float dpi = 96;SDL_GetDisplayDPI(0, NULL, &dpi, NULL);
        double scale = dpi>96?dpi/96:1;
        double max_width = available.w<1280?available.w:1280, max_height = available.h<720?available.h:720;
        if (scale*SETUP_WIDTH>max_width) scale = max_width/SETUP_WIDTH;
        if (scale*SETUP_HEIGHT>max_height) scale = max_height/SETUP_HEIGHT;
        int width = (int)(SETUP_WIDTH*scale), height = (int)(SETUP_HEIGHT*scale);
        window = SDL_CreateWindow("Catherine Full Body Setup", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                  width, height, SDL_WINDOW_HIDDEN);
        if (window) {
            icon = catherine_game_icon_png();catherine_set_window_icon(window, icon);
            CatherineIconPng png = {catherine_setup_logo_start,(uintptr_t)catherine_setup_logo_end-(uintptr_t)catherine_setup_logo_start};
            logo = cairo_image_surface_create_from_png_stream(catherine_read_icon_png, &png);
            SDL_SetWindowMinimumSize(window, width, height);SDL_SetWindowMaximumSize(window, width, height);
        }
    }
    CatherineIconPng paper={catherine_setup_paper_start,(uintptr_t)catherine_setup_paper_end-(uintptr_t)catherine_setup_paper_start},brush={catherine_setup_brush_start,(uintptr_t)catherine_setup_brush_end-(uintptr_t)catherine_setup_brush_start};
    setup_paper=cairo_image_surface_create_from_png_stream(catherine_read_icon_png,&paper);setup_brush=cairo_image_surface_create_from_png_stream(catherine_read_icon_png,&brush);
    CatherineSetupProgress progress = {0};int shown=0,focus=-1,select_all=0;catherine_setup_copy(progress.stage, sizeof progress.stage, setup_game_prompt);
    if(!window){fprintf(stderr,"Could not create the setup window.\n");kill(child,SIGTERM);}
    int cancelling = 0, redraw = 1;char buffer[32768];size_t used = 0;pid_t result;
    while ((result = waitpid(child, status, WNOHANG)) == 0 || (result < 0 && errno == EINTR)) {
        ssize_t count = read(fd, buffer+used, sizeof buffer-used-1);
        if (count > 0) {
            used += (size_t)count;buffer[used] = 0;char *line = buffer, *end;
            while ((end = strchr(line, '\n'))) {
                *end = 0;catherine_parse_setup_progress(line, &progress);if(window&&!shown){SDL_ShowWindow(window);shown=1;}line = end+1;redraw = 1;
            }
            used -= (size_t)(line-buffer);memmove(buffer, line, used);if (used == sizeof buffer-1) used = 0;
        }
        // Never leave the child waiting for an invisible button if SDL failed.
        if (!window && progress.waiting) {
            if (send(command_fd, progress.waiting==2?"no\n":"select\n", progress.waiting==2?3:7, MSG_NOSIGNAL) < 0) kill(child, SIGINT);
            progress.waiting = 0;progress.picker_open = 1;
        }
        if (window) {
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if(progress.page==1&&event.type==SDL_MOUSEBUTTONUP){int ww,hh;SDL_GetWindowSize(window,&ww,&hh);int px=event.button.x*SETUP_WIDTH/ww,py=event.button.y*SETUP_HEIGHT/hh;focus=-1;for(int r=0;r<3;r++)if(px>=205&&px<695&&py>=215+r*70&&py<=257+r*70&&(progress.enabled&(1<<r)))focus=r;if(focus>=0){SDL_StartTextInput();select_all=1;continue;}SDL_StopTextInput();}
                if(progress.page==1&&focus>=0){
                    char*path=progress.paths[focus];size_t length=strlen(path);
                    if(event.type==SDL_TEXTINPUT){if(select_all)path[0]=0;select_all=0;size_t remain=4095-strlen(path);strncat(path,event.text.text,remain);redraw=1;continue;}
                    if(event.type==SDL_KEYDOWN){
                        SDL_Keycode key=event.key.keysym.sym;
                        if((event.key.keysym.mod&KMOD_CTRL)&&key==SDLK_a){select_all=1;continue;}
                        if((event.key.keysym.mod&KMOD_CTRL)&&key==SDLK_v){char*paste=SDL_GetClipboardText();if(select_all)path[0]=0;select_all=0;for(char*q=paste;*q;++q)if(*q=='\n'||*q=='\r'||*q=='\t')*q=' ';strncat(path,paste,4095-strlen(path));SDL_free(paste);redraw=1;continue;}
                        if(key==SDLK_BACKSPACE){if(select_all)path[0]=0;else if(length){do{--length;}while(length&&((unsigned char)path[length]&0xc0)==0x80);path[length]=0;}select_all=0;redraw=1;continue;}
                        if(key==SDLK_RETURN||key==SDLK_KP_ENTER){char message[4120];int n=snprintf(message,sizeof message,"path%d\t%s\n",focus,path);send(command_fd,message,n,MSG_NOSIGNAL);focus=-1;progress.picker_open=1;SDL_StopTextInput();continue;}
                    }
                }
                int close=event.type==SDL_QUIT||(event.type==SDL_WINDOWEVENT&&event.window.event==SDL_WINDOWEVENT_CLOSE);
                int back=event.type==SDL_KEYDOWN&&event.key.keysym.sym==SDLK_ESCAPE;
                if(close&&progress.page==7){close=0;back=1;}
                int activate=event.type==SDL_KEYDOWN&&!event.key.repeat&&(event.key.keysym.sym==SDLK_RETURN||event.key.keysym.sym==SDLK_KP_ENTER||event.key.keysym.sym==SDLK_SPACE);
                if(event.type==SDL_KEYDOWN&&progress.page==0&&(event.key.keysym.sym==SDLK_TAB||event.key.keysym.sym==SDLK_RIGHT||event.key.keysym.sym==SDLK_LEFT)){progress.hovered=progress.hovered==2?1:2;redraw=1;}
                int x=progress.page==0?(progress.hovered==2?650:230):785,y=progress.page==0?280:475,w,h;SDL_GetWindowSize(window,&w,&h);
                if(event.type==SDL_MOUSEMOTION||event.type==SDL_MOUSEBUTTONUP){x=(event.type==SDL_MOUSEMOTION?event.motion.x:event.button.x)*SETUP_WIDTH/w;y=(event.type==SDL_MOUSEMOTION?event.motion.y:event.button.y)*SETUP_HEIGHT/h;activate=event.type==SDL_MOUSEBUTTONUP&&event.button.button==SDL_BUTTON_LEFT;redraw=1;}
                if(event.type==SDL_KEYDOWN&&progress.page==9){
                    SDL_Keycode key=event.key.keysym.sym;
                    int delta=key==SDLK_TAB?((event.key.keysym.mod&KMOD_SHIFT)?-1:1):key==SDLK_LEFT?-1:key==SDLK_RIGHT?1:key==SDLK_DOWN?2:key==SDLK_UP?-2:0;
                    int n=setup_language_count+2;
                    int f=progress.language_focus=(progress.language_focus+delta+n)%n;
                    if(f<setup_language_count){x=60+420*(f%2);y=230+43*(f/2);}
                    else x=f==setup_language_count?615:785;
                    redraw=1;
                }
                int wheel=event.type==SDL_MOUSEWHEEL?event.wheel.y:0;
                if(event.type==SDL_KEYDOWN&&progress.page==7){
                    SDL_Keycode key=event.key.keysym.sym;
                    if(key==SDLK_LEFT||key==SDLK_RIGHT||key==SDLK_TAB){
                        progress.skip_selected=key==SDLK_TAB?!progress.skip_selected:key==SDLK_RIGHT;
                        redraw=1;continue;
                    }
                    if(key==SDLK_UP||key==SDLK_DOWN)wheel=key==SDLK_UP?1:-1;
                    if(key==SDLK_PAGEUP||key==SDLK_PAGEDOWN)wheel=key==SDLK_PAGEUP?NOTES_VISIBLE:-NOTES_VISIBLE;
                    x=progress.skip_selected?785:615;
                }
                if(event.type==SDL_KEYDOWN&&progress.page==3){if(event.key.keysym.sym==SDLK_UP)wheel=1;if(event.key.keysym.sym==SDLK_DOWN)wheel=-1;}
                const char*command=setup_command(&progress,x,y,activate,back,wheel);if(wheel)redraw=1;
                if(close||(back&&progress.page==0)||command&&!strcmp(command,"cancel")){
                    if(!cancelling){kill(child,SIGINT);shutdown(command_fd,SHUT_WR);cancelling=redraw=1;}
                }else if(command&&!cancelling){if(!strncmp(command,"browse",6)||!strcmp(command,"select"))progress.picker_open=1;send(command_fd,command,strlen(command),MSG_NOSIGNAL);send(command_fd,"\n",1,MSG_NOSIGNAL);redraw=1;}
                if (event.type == SDL_WINDOWEVENT) redraw = 1;
            }
            if (redraw || (progress.percent<0&&!progress.waiting&&!progress.picker_open&&!cancelling)) {
                catherine_draw_setup(window, logo, &progress, cancelling);redraw = 0;
            }
        }
        if (video) SDL_Delay(35);else usleep(35000);
    }
    cairo_surface_destroy(setup_paper);cairo_surface_destroy(setup_brush);setup_paper=setup_brush=NULL;
    if (logo) cairo_surface_destroy(logo);if (icon) cairo_surface_destroy(icon);
    if (window) SDL_DestroyWindow(window);if (video) SDL_QuitSubSystem(SDL_INIT_VIDEO);
    close(fd);close(command_fd);return result;
}
