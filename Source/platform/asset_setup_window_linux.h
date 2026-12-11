#pragma once
#include "window_icon_linux.h"
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

// Match the Windows setup's client size, spacing, logo and single action.
enum { SETUP_WIDTH = 620, SETUP_HEIGHT = 325 };
static const SDL_Rect setup_action_button = {460, 257, 128, 36};
static const SDL_Rect setup_no_button = {310, 257, 128, 36};
static const char setup_game_prompt[] = "Select your extracted game files. The game version is detected automatically.";
typedef struct {
    char stage[560], detail[1024];
    int percent, waiting, picker_open, hovered;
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
static void catherine_setup_wrapped(cairo_t *cr, const char *text, double x, double y, double width) {
    catherine_setup_font(cr, 14.67, CAIRO_FONT_WEIGHT_NORMAL);
    for (int line = 0; *text && line < 2; ++line) {
        char buffer[1024];size_t last_space = 0, count = 0;
        while (text[count] && text[count] != '\n' && count < sizeof buffer - 5) {
            size_t end = count + 1;
            while (text[end] && ((unsigned char)text[end] & 0xc0) == 0x80) ++end;
            if (end >= sizeof buffer) break;
            memcpy(buffer, text, end);buffer[end] = 0;
            cairo_text_extents_t extents;cairo_text_extents(cr, buffer, &extents);
            if (extents.x_advance > width && count) { if (last_space) count = last_space;break; }
            if (text[count] == ' ') last_space = count;
            count = end;
        }
        if (!count) break;
        memcpy(buffer, text, count);buffer[count] = 0;
        cairo_move_to(cr, x, y + line * 21);cairo_show_text(cr, buffer);
        text += count;while (*text == ' ' || *text == '\n') ++text;
    }
}
static void catherine_draw_setup(SDL_Window *window, cairo_surface_t *logo,
                                 const CatherineSetupProgress *progress, int cancelling) {
    SDL_Surface *target = SDL_GetWindowSurface(window);if (!target) return;
    cairo_surface_t *image = cairo_image_surface_create(CAIRO_FORMAT_RGB24, target->w, target->h);
    cairo_t *cr = cairo_create(image);
    cairo_scale(cr, target->w / (double)SETUP_WIDTH, target->h / (double)SETUP_HEIGHT);
    cairo_set_source_rgb(cr, 240.0/255, 240.0/255, 240.0/255);cairo_paint(cr);
    if (cairo_surface_status(logo) == CAIRO_STATUS_SUCCESS) {
        double width = cairo_image_surface_get_width(logo), height = cairo_image_surface_get_height(logo);
        double scale = 100.0/width;if (70.0/height < scale) scale = 70.0/height;
        cairo_save(cr);cairo_translate(cr, 32+(100-width*scale)/2, 32+(70-height*scale)/2);
        cairo_scale(cr, scale, scale);cairo_set_source_surface(cr, logo, 0, 0);cairo_paint(cr);cairo_restore(cr);
    }
    cairo_set_source_rgb(cr, 0, 0, 0);
    catherine_setup_text(cr, "Catherine Full Body Setup", 150, 76, 24, CAIRO_FONT_WEIGHT_BOLD);
    catherine_setup_wrapped(cr, cancelling ? "Cancelling setup…" : progress->stage, 32, 143, 556);
    cairo_save(cr);cairo_rectangle(cr, 32, 178, 556, 22);cairo_clip(cr);
    catherine_setup_text(cr, progress->detail, 32, 194, 13.5, CAIRO_FONT_WEIGHT_NORMAL);cairo_restore(cr);
    cairo_set_source_rgb(cr, .74, .74, .74);cairo_rectangle(cr, 32, 208, 556, 24);cairo_fill(cr);
    cairo_set_source_rgb(cr, .90, .90, .90);cairo_rectangle(cr, 33, 209, 554, 22);cairo_fill(cr);
    if (progress->percent >= 0) {
        cairo_set_source_rgb(cr, .02, .69, .15);cairo_rectangle(cr, 33, 209, 554*progress->percent/100.0, 22);cairo_fill(cr);
    } else if (!progress->waiting && !progress->picker_open && !cancelling) {
        double start = (SDL_GetTicks64()%1600)/1600.0*554;
        cairo_set_source_rgb(cr, .02, .69, .15);
        cairo_rectangle(cr, 33+start, 209, start>454?554-start:100, 22);cairo_fill(cr);
    }
    const SDL_Rect *button = &setup_action_button;
    int disabled = cancelling || progress->picker_open;
    cairo_set_source_rgb(cr, progress->hovered&&!disabled?.90:.98, progress->hovered&&!disabled?.95:.98, .98);
    cairo_rectangle(cr, button->x, button->y, button->w, button->h);cairo_fill(cr);
    if (disabled) cairo_set_source_rgb(cr, .70, .70, .70);
    else if (progress->waiting || progress->hovered) cairo_set_source_rgb(cr, 0, .47, .84);
    else cairo_set_source_rgb(cr, .44, .44, .44);
    cairo_set_line_width(cr, progress->waiting&&!disabled?2:1);
    cairo_rectangle(cr, button->x+.5, button->y+.5, button->w-1, button->h-1);cairo_stroke(cr);
    const char *label = cancelling?"Cancelling…":progress->waiting==2?"Yes":progress->waiting?"Select Folder":progress->picker_open?"Selecting…":"Cancel";
    catherine_setup_font(cr, 14.67, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_text_extents_t extents;cairo_text_extents(cr, label, &extents);
    cairo_set_source_rgb(cr, disabled?.45:0, disabled?.45:0, disabled?.45:0);
    cairo_move_to(cr, button->x+(button->w-extents.x_advance)/2, button->y+23);cairo_show_text(cr, label);
    if(progress->waiting==2){
        cairo_set_source_rgb(cr,.98,.98,.98);cairo_rectangle(cr,setup_no_button.x,setup_no_button.y,setup_no_button.w,setup_no_button.h);cairo_fill_preserve(cr);cairo_set_source_rgb(cr,.44,.44,.44);cairo_stroke(cr);
        catherine_setup_text(cr,"No",setup_no_button.x+53,setup_no_button.y+23,14.67,CAIRO_FONT_WEIGHT_NORMAL);
    }
    cairo_destroy(cr);cairo_surface_flush(image);
    if (SDL_LockSurface(target) == 0) {
        SDL_ConvertPixels(target->w, target->h, SDL_PIXELFORMAT_RGB888,
            cairo_image_surface_get_data(image), cairo_image_surface_get_stride(image),
            target->format->format, target->pixels, target->pitch);
        SDL_UnlockSurface(target);SDL_UpdateWindowSurface(window);
    }
    cairo_surface_destroy(image);
}
static void catherine_parse_setup_progress(char *line, CatherineSetupProgress *progress) {
    if ((line[0] != 'P' && line[0] != 'Q' && line[0] != 'U') || line[1] != '\t') return;
    int waiting = line[0] == 'U'?2:line[0] == 'Q';char *number = line+2;
    char *stage = strchr(number, '\t');if (!stage) return;*stage++ = 0;
    char *detail = strchr(stage, '\t');if (!detail) return;*detail++ = 0;
    int value = atoi(number);progress->percent = waiting?0:value<0?-1:value<=100?value:100;
    progress->waiting = waiting;progress->picker_open = 0;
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
            SDL_SetWindowMinimumSize(window, width, height);SDL_SetWindowMaximumSize(window, width, height);SDL_ShowWindow(window);
        }
    }
    CatherineSetupProgress progress = {0};catherine_setup_copy(progress.stage, sizeof progress.stage, setup_game_prompt);
    int cancelling = 0, redraw = 1;char buffer[4096];size_t used = 0;pid_t result;
    while ((result = waitpid(child, status, WNOHANG)) == 0 || (result < 0 && errno == EINTR)) {
        ssize_t count = read(fd, buffer+used, sizeof buffer-used-1);
        if (count > 0) {
            used += (size_t)count;buffer[used] = 0;char *line = buffer, *end;
            while ((end = strchr(line, '\n'))) {
                *end = 0;catherine_parse_setup_progress(line, &progress);line = end+1;redraw = 1;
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
                int cancel = event.type == SDL_QUIT ||
                    (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE) ||
                    (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE);
                int activate = event.type == SDL_KEYDOWN && !event.key.repeat &&
                    (event.key.keysym.sym == SDLK_RETURN || event.key.keysym.sym == SDLK_KP_ENTER || event.key.keysym.sym == SDLK_SPACE);
                if (event.type == SDL_MOUSEMOTION || (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT)) {
                    int width, height;SDL_GetWindowSize(window, &width, &height);
                    int x = event.type==SDL_MOUSEMOTION?event.motion.x:event.button.x;
                    int y = event.type==SDL_MOUSEMOTION?event.motion.y:event.button.y;
                    SDL_Point point = {x*SETUP_WIDTH/width,y*SETUP_HEIGHT/height};
                    progress.hovered = SDL_PointInRect(&point, &setup_action_button);redraw = 1;
                    if (event.type == SDL_MOUSEBUTTONUP) {
                        if(progress.waiting==2&&SDL_PointInRect(&point,&setup_no_button)){
                            send(command_fd,"no\n",3,MSG_NOSIGNAL);progress.waiting=0;progress.picker_open=0;redraw=1;continue;
                        }
                        activate = progress.hovered;
                    }
                }
                if (activate && !cancelling && !progress.picker_open) {
                    if (progress.waiting) {
                        if (send(command_fd, progress.waiting==2?"yes\n":"select\n", progress.waiting==2?4:7, MSG_NOSIGNAL) < 0) cancel = 1;
                        else {progress.waiting = 0;progress.picker_open = 1;redraw = 1;}
                    } else cancel = 1;
                }
                if(cancel && progress.waiting==2 && !cancelling){
                    send(command_fd,"no\n",3,MSG_NOSIGNAL);progress.waiting=0;progress.picker_open=0;redraw=1;continue;
                }
                if (cancel && !cancelling) {
                    kill(child, SIGINT);shutdown(command_fd, SHUT_WR);cancelling = redraw = 1;
                }
                if (event.type == SDL_WINDOWEVENT) redraw = 1;
            }
            if (redraw || (progress.percent<0&&!progress.waiting&&!progress.picker_open&&!cancelling)) {
                catherine_draw_setup(window, logo, &progress, cancelling);redraw = 0;
            }
        }
        if (video) SDL_Delay(35);else usleep(35000);
    }
    if (logo) cairo_surface_destroy(logo);if (icon) cairo_surface_destroy(icon);
    if (window) SDL_DestroyWindow(window);if (video) SDL_QuitSubSystem(SDL_INIT_VIDEO);
    close(fd);close(command_fd);return result;
}
