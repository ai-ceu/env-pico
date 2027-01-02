// Ceu: the functions of `env.ceu` that are larger, and the conversions of
// records.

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

// For tests, CEU_FRAMES=n:ms:path runs `n` frames of `ms` each, with no wait,
// and saves the last one. CEU_CLICK=f emits one `:mouse.button.dn` before the
// frame `f`, counted from 1.
static struct {
    int  n, ms, click, frame;
    char path[256];
    Pico_Event e;
    Uint64 old;
} ceu_f;

// Waits for an input or for the next frame, and returns the time that passed.
static long ceu_frame (void) {
    if (ceu_f.old == 0) {
        ceu_f.n = -1;
        if (getenv("CEU_FRAMES")) {
            sscanf(getenv("CEU_FRAMES"), "%d:%d:%255s", &ceu_f.n, &ceu_f.ms, ceu_f.path);
        }
        if (getenv("CEU_CLICK")) {
            ceu_f.click = atoi(getenv("CEU_CLICK"));
        }
        pico_set_expert(1, 30);
        ceu_f.old = SDL_GetPerformanceCounter();
    }
    pico_input_event_timeout(&ceu_f.e, PICO_EVENT_ANY, ceu_f.ms ? 0 : -1);
    ceu_f.frame++;
    Uint64 now = SDL_GetPerformanceCounter();
    long us = (now-ceu_f.old) * 1000000 / SDL_GetPerformanceFrequency();
    ceu_f.old = now;
    return ceu_f.ms ? ceu_f.ms*1000L : us;
}

static bool ceu_input (void) {
    if (ceu_f.e.type==PICO_EVENT_MOUSE_BUTTON_DN || ceu_f.frame==ceu_f.click) {
        ceu_emit(EVT_mouse_button_dn, NULL);
    }
    return ceu_f.e.type == PICO_EVENT_QUIT;
}

static bool ceu_draw (void) {
    pico_output_clear();
    ceu_emit(EVT_draw, NULL);
    pico_output_present(1);
    return ceu_f.frame == ceu_f.n;
}

static void ceu_close (void) {
    if (ceu_f.path[0]) {
        pico_output_screenshot(NULL, ceu_f.path, NULL);
    }
    pico_close();
}
