// Ceu: the environment of pico, included by the generated code.

#include <stdio.h>
#include <stdlib.h>
#include "pico.h"

enum { EVT_clock = EVT_ENV, EVT_draw };
typedef long Ceu_clock;         // microseconds since the previous frame

// A call with a record `[...]` is a macro, which gives the record its type.

typedef struct { const char* path; }            Ceu_Image;
typedef struct { char mode; float x, y, w, h; } Ceu_Rect;

static Pico_Layer* ceu_layer_image (Ceu_Image i) {
    return pico_layer_image(NULL, i.path);
}

static void ceu_draw_layer (Pico_Layer* layer, Ceu_Rect r) {
    Pico_Rel_Rect rect = { r.mode, {r.x,r.y,r.w,r.h}, PICO_ANCHOR_C };
    pico_output_draw_layer(layer, &rect);
}

#define pico_open(...)                pico_open(&(Pico_App) __VA_ARGS__)
#define pico_layer_image(...)         ceu_layer_image((Ceu_Image) __VA_ARGS__)
#define pico_output_draw_layer(l,...) ceu_draw_layer(l, (Ceu_Rect) __VA_ARGS__)

// Each frame emits the time, and then `:draw`, between a clear and a present.
// For tests, CEU_FRAMES=n:ms:path runs `n` frames of `ms` each, with no wait,
// and saves the last one.
int main (void) {
    int  n = -1, ms = 0;
    char path[256] = "";
    if (getenv("CEU_FRAMES")) {
        sscanf(getenv("CEU_FRAMES"), "%d:%d:%255s", &n, &ms, path);
    }

    ceu_go(0);
    pico_set_expert(1, 30);
    Uint64 old = SDL_GetPerformanceCounter();
    while (n != 0) {
        Pico_Event e;
        pico_input_event_timeout(&e, PICO_EVENT_ANY, ms ? 0 : -1);
        if (e.type == PICO_EVENT_QUIT) {
            break;
        }
        Uint64 now = SDL_GetPerformanceCounter();
        Ceu_clock us = ms ? ms*1000L : (now-old) * 1000000 / SDL_GetPerformanceFrequency();
        old = now;
#ifdef CEU_CLOCK
        ceu_clock(us);
#endif
        ceu_emit(EVT_clock, &us);
        pico_output_clear();
        ceu_emit(EVT_draw, NULL);
        pico_output_present(1);
        if (n > 0) {
            n--;
        }
    }
    if (path[0]) {
        pico_output_screenshot(NULL, path, NULL);
    }
    pico_close();
    return 0;
}
