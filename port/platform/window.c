/* Platform layer, M1: the SDL3 window, vsync pacing and the controller (docs/PORT.md M1, docs/PORT-DESIGN.md sections 2-3).
 * Only with --window [SCALE]: headless runs never initialise SDL. Each sceGsSyncV (port_frame) shows the GS display output
 * (gs_display, the same image --png writes) letterboxed at 4:3, pumps events and paces to 59.94 Hz (NTSC field rate;
 * --no-pace runs as fast as it can). Closing the window ends the run like --frames (report, exit 0).
 * Input reaches the game only through libpad (port/sdk/pad.c reads port_input_buttons/port_input_sticks): a gamepad
 * (SDL's standard layout: south CROSS, east CIRCLE, west SQUARE, north TRIANGLE, shoulders L1/R1, triggers L2/R2, back SELECT,
 * start START, stick clicks L3/R3, d-pad, both sticks analog) and the keyboard (docs/PORT.md 'Window and input'):
 *   arrows d-pad, Enter START, Backspace SELECT, Z SQUARE, X CROSS, A TRIANGLE, S CIRCLE, Q L1, W R1, E L2, R R2.
 * --key FRAME[+N]:KEY[,KEY...] (repeatable) pushes SDL key events (SDL scancode names) through the same event queue, for
 * scripted tests of the windowed input path; --window-shot N OUT.png reads back what the window shows at sceGsSyncV call N.
 * The game runs with the EE's MXCSR (round toward zero, FTZ/DAZ); SDL is called with the default MXCSR (FENCE). */
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ps2rt.h"
#include "../gs/gs.h"

static SDL_Window *win;
static SDL_Renderer *ren;
static SDL_Texture *tex;
static int tex_w, tex_h, pace = 1;
static Uint64 next_ns;
static unsigned short kb_mask;          /* libpad bit order (pad.c names[]): 1 = held */
static SDL_Gamepad *pad;

/* MXCSR fence: SDL code expects round-to-nearest and IEEE denormals */
static unsigned int saved_mx;
static void fence_in(void) { unsigned int d = 0x1F80; __asm__ volatile("stmxcsr %0" : "=m"(saved_mx)); __asm__ volatile("ldmxcsr %0" : : "m"(d)); }
static void fence_out(void) { __asm__ volatile("ldmxcsr %0" : : "m"(saved_mx)); }

enum { B_SELECT, B_L3, B_R3, B_START, B_UP, B_RIGHT, B_DOWN, B_LEFT, B_L2, B_R2, B_L1, B_R1, B_TRIANGLE, B_CIRCLE, B_CROSS, B_SQUARE };
static int key_button(SDL_Scancode s)
{
    switch (s) {
    case SDL_SCANCODE_UP: return B_UP;        case SDL_SCANCODE_DOWN: return B_DOWN;
    case SDL_SCANCODE_LEFT: return B_LEFT;    case SDL_SCANCODE_RIGHT: return B_RIGHT;
    case SDL_SCANCODE_RETURN: return B_START; case SDL_SCANCODE_BACKSPACE: return B_SELECT;
    case SDL_SCANCODE_Z: return B_SQUARE;     case SDL_SCANCODE_X: return B_CROSS;
    case SDL_SCANCODE_A: return B_TRIANGLE;   case SDL_SCANCODE_S: return B_CIRCLE;
    case SDL_SCANCODE_Q: return B_L1;         case SDL_SCANCODE_W: return B_R1;
    case SDL_SCANCODE_E: return B_L2;         case SDL_SCANCODE_R: return B_R2;
    default: return -1;
    }
}
static const struct { SDL_GamepadButton g; int b; } padmap[] = {
    { SDL_GAMEPAD_BUTTON_SOUTH, B_CROSS }, { SDL_GAMEPAD_BUTTON_EAST, B_CIRCLE }, { SDL_GAMEPAD_BUTTON_WEST, B_SQUARE },
    { SDL_GAMEPAD_BUTTON_NORTH, B_TRIANGLE }, { SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, B_L1 }, { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, B_R1 },
    { SDL_GAMEPAD_BUTTON_BACK, B_SELECT }, { SDL_GAMEPAD_BUTTON_START, B_START }, { SDL_GAMEPAD_BUTTON_LEFT_STICK, B_L3 },
    { SDL_GAMEPAD_BUTTON_RIGHT_STICK, B_R3 }, { SDL_GAMEPAD_BUTTON_DPAD_UP, B_UP }, { SDL_GAMEPAD_BUTTON_DPAD_DOWN, B_DOWN },
    { SDL_GAMEPAD_BUTTON_DPAD_LEFT, B_LEFT }, { SDL_GAMEPAD_BUTTON_DPAD_RIGHT, B_RIGHT },
};

/* --key FRAME[+N]:KEY[,KEY...]: key-down events at FRAME, key-up at FRAME+N (default 4) */
static struct { unsigned frame; SDL_Scancode sc; int down; } keys[512];
static int nkeys;
int port_key_script(const char *spec)
{
    char *end, buf[256];
    unsigned from = (unsigned)strtoul(spec, &end, 10), n = 4;
    if (*end == '+') n = (unsigned)strtoul(end + 1, &end, 10);
    if (*end != ':') return -1;
    strncpy(buf, end + 1, sizeof buf - 1); buf[sizeof buf - 1] = 0;
    for (char *t = strtok(buf, ","); t; t = strtok(NULL, ",")) {
        SDL_Scancode sc = SDL_GetScancodeFromName(t);
        if (sc == SDL_SCANCODE_UNKNOWN || nkeys + 2 > 512) return -1;
        keys[nkeys].frame = from; keys[nkeys].sc = sc; keys[nkeys++].down = 1;
        keys[nkeys].frame = from + n; keys[nkeys].sc = sc; keys[nkeys++].down = 0;
    }
    return 0;
}

static struct { unsigned frame; const char *path; } shots[16];
static int nshots;
void port_window_shot_at(unsigned frame, const char *path) { if (nshots < 16) { shots[nshots].frame = frame; shots[nshots].path = path; nshots++; } }
void port_window_nopace(void) { pace = 0; }
int port_window_on(void) { return win != 0; }

void port_window_open(int scale)
{
    fence_in();
    if (scale < 1) scale = 2;
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) { fprintf(stderr, "port: SDL_Init: %s\n", SDL_GetError()); exit(2); }
    if (!SDL_CreateWindowAndRenderer("KOF XI (port)", 640 * scale, 480 * scale, SDL_WINDOW_RESIZABLE, &win, &ren)) {
        fprintf(stderr, "port: cannot open the window: %s\n", SDL_GetError()); exit(2);
    }
    SDL_SetRenderVSync(ren, 0);       /* pacing is ours (59.94 Hz), not the monitor's */
    port_log("window: %dx%d, renderer %s, pacing %s", 640 * scale, 480 * scale, SDL_GetRendererName(ren), pace ? "59.94 Hz" : "off");
    next_ns = SDL_GetTicksNS();
    fence_out();
}

static void open_pad(SDL_JoystickID id)
{
    if (pad) return;
    if ((pad = SDL_OpenGamepad(id))) port_log("window: gamepad %s on port 0", SDL_GetGamepadName(pad));
}

static void events(void)
{
    SDL_Event e;
    for (int i = 0; i < nkeys; i++) if (keys[i].frame == port_frames) {
        SDL_Event k; memset(&k, 0, sizeof k);
        k.type = keys[i].down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
        k.key.scancode = keys[i].sc; k.key.down = keys[i].down; k.key.windowID = SDL_GetWindowID(win);
        SDL_PushEvent(&k);
        port_log("window: frame %u: key %s %s (scripted)", port_frames, SDL_GetScancodeName(keys[i].sc), keys[i].down ? "down" : "up");
    }
    while (SDL_PollEvent(&e)) {
        int b;
        switch (e.type) {
        case SDL_EVENT_QUIT: case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            fence_out(); port_log("window closed at frame %u", port_frames); port_report(); exit(0);
        case SDL_EVENT_KEY_DOWN: case SDL_EVENT_KEY_UP:
            if (e.key.repeat || (b = key_button(e.key.scancode)) < 0) break;
            if (e.type == SDL_EVENT_KEY_DOWN) kb_mask |= (unsigned short)(1u << b); else kb_mask &= (unsigned short)~(1u << b);
            break;
        case SDL_EVENT_GAMEPAD_ADDED: open_pad(e.gdevice.which); break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            if (pad && SDL_GetGamepadID(pad) == e.gdevice.which) { SDL_CloseGamepad(pad); pad = 0; port_log("window: gamepad removed"); }
            break;
        }
    }
}

static void present(void)
{
    static u32 img[1024 * 1024];
    int w = 0, h = 0, ww, wh;
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderClear(ren);
    if (gs_display(img, &w, &h) && w > 0 && h > 0) {
        if (!tex || w != tex_w || h != tex_h) {
            if (tex) SDL_DestroyTexture(tex);
            tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, w, h);
            SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_LINEAR);
            tex_w = w; tex_h = h;
            port_log("window: display %dx%d", w, h);
        }
        for (int i = 0; i < w * h; i++) img[i] |= 0xFF000000u;   /* the display output is opaque (PNG writes RGB only) */
        SDL_UpdateTexture(tex, NULL, img, w * 4);
        SDL_GetCurrentRenderOutputSize(ren, &ww, &wh);
        float dw = (float)ww, dh = dw * 3.0f / 4.0f;
        if (dh > (float)wh) { dh = (float)wh; dw = dh * 4.0f / 3.0f; }
        SDL_FRect dst = { ((float)ww - dw) / 2, ((float)wh - dh) / 2, dw, dh };
        SDL_RenderTexture(ren, tex, NULL, &dst);
    }
    for (int i = 0; i < nshots; i++) if (shots[i].frame == port_frames) {
        SDL_Surface *s = SDL_RenderReadPixels(ren, NULL), *c = s ? SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32) : 0;
        if (!c) { port_log("window: frame %u: cannot read the window back: %s", port_frames, SDL_GetError()); continue; }
        u32 *px = malloc((size_t)c->w * (size_t)c->h * 4);
        for (int y = 0; y < c->h; y++) memcpy(px + y * c->w, (char *)c->pixels + y * c->pitch, (size_t)c->w * 4);
        if (gs_png_write(shots[i].path, px, c->w, c->h)) port_log("window: cannot write %s", shots[i].path);
        else port_log("window: frame %u (window %dx%d) written to %s", port_frames, c->w, c->h, shots[i].path);
        free(px); SDL_DestroySurface(c); SDL_DestroySurface(s);
    }
    SDL_RenderPresent(ren);
}

/* one vsync in windowed mode: show the frame, take input, wait for the next 1/59.94 s tick */
void port_window_frame(void)
{
    if (!win) return;
    fence_in();
    present();
    events();
    if (pace) {
        const Uint64 period = 1000000000ull * 1001 / 60000;   /* 16.683 ms */
        Uint64 now = SDL_GetTicksNS();
        next_ns += period;
        if (next_ns > now) SDL_DelayPrecise(next_ns - now);
        else if (now - next_ns > 100000000ull) next_ns = now;   /* more than 100 ms behind (a load): restart the clock */
    }
    fence_out();
}

/* libpad's view (pad.c): buttons held on the keyboard or the gamepad, libpad bit order, 1 = held */
unsigned short port_input_buttons(void)
{
    unsigned short m = kb_mask;
    if (!pad) return m;
    fence_in();
    for (unsigned i = 0; i < sizeof padmap / sizeof padmap[0]; i++) if (SDL_GetGamepadButton(pad, padmap[i].g)) m |= (unsigned short)(1u << padmap[i].b);
    if (SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 16384) m |= 1u << B_L2;
    if (SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 16384) m |= 1u << B_R2;
    fence_out();
    return m;
}
/* the analog bytes of the DualShock frame (data[4..7]: right X, right Y, left X, left Y; 0x00-0xFF, rest 0x7F); 0 = no gamepad */
int port_input_sticks(unsigned char out[4])
{
    static const SDL_GamepadAxis ax[4] = { SDL_GAMEPAD_AXIS_RIGHTX, SDL_GAMEPAD_AXIS_RIGHTY, SDL_GAMEPAD_AXIS_LEFTX, SDL_GAMEPAD_AXIS_LEFTY };
    if (!pad) return 0;
    fence_in();
    for (int i = 0; i < 4; i++) {
        int v = SDL_GetGamepadAxis(pad, ax[i]);
        out[i] = (unsigned char)(v > -4096 && v < 4096 ? 0x7F : (v + 32768) >> 8);
    }
    fence_out();
    return 1;
}
