// Ceu: the main loop of pico, and the conversions of records, included by
// `env.ceu`.

#include <stdio.h>
#include <stdlib.h>

static void ceu_open (Ceu_App app) {
    Pico_App a = { .title=app.title, .dim={app.dim.mode, {app.dim.w,app.dim.h}} };
    pico_open(&a);
}

static Pico_Rel_Rect ceu_rect (Ceu_Rect r) {
    return (Pico_Rel_Rect) { r.mode, {r.x,r.y,r.w,r.h}, PICO_ANCHOR_C };
}

static void ceu_draw_layer (Pico_Layer* layer, Ceu_Rect r) {
    Pico_Rel_Rect rect = ceu_rect(r);
    pico_output_draw_layer(layer, &rect);
}

static Ceu_Dim ceu_get_image (Pico_Layer* layer, Ceu_Dim d) {
    Pico_Rel_Dim dim = { .mode=d.mode, {d.w,d.h} };
    pico_get_image_layer(&dim, layer);
    return (Ceu_Dim) { d.mode, dim.w, dim.h };
}

static bool ceu_vs_rect_rect (Ceu_Rect r1, Ceu_Rect r2) {
    Pico_Rel_Rect a = ceu_rect(r1), b = ceu_rect(r2);
    return pico_vs_rect_rect(NULL, &a, NULL, &b);
}

// Each frame emits the time, and then `:draw`, between a clear and a present.
// For tests, CEU_FRAMES=n:ms:path runs `n` frames of `ms` each, with no wait,
// and saves the last one. CEU_CLICK=f emits one `:mouse.button.dn` before the
// frame `f`, counted from 1.
int main (void) {
    int  n = -1, ms = 0;
    char path[256] = "";
    if (getenv("CEU_FRAMES")) {
        sscanf(getenv("CEU_FRAMES"), "%d:%d:%255s", &n, &ms, path);
    }

    int click = getenv("CEU_CLICK") ? atoi(getenv("CEU_CLICK")) : 0;
    int frame = 0;

    ceu_go(0);
    pico_set_expert(1, 30);
    Uint64 old = SDL_GetPerformanceCounter();
    while (n != 0) {
        Pico_Event e;
        pico_input_event_timeout(&e, PICO_EVENT_ANY, ms ? 0 : -1);
        if (e.type == PICO_EVENT_QUIT) {
            break;
        }
        frame++;
        if (e.type==PICO_EVENT_MOUSE_BUTTON_DN || frame==click) {
            ceu_emit(EVT_mouse_button_dn, NULL);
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
