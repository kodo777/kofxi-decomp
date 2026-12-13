/* NON-MATCHING best attempt: best 99.8%: fixed the delay-slot sw by writing the compares as v > 128 / v > 255 on an int temp (like matched menu_fadeOutTask; >= 129 / >= 256 materialise slti into v0/v1 and put sw before it) 98.2->98.6; dropping the optimize_for_size pragma (it moves 0.05f into rodata) 98.6->99.8. Only diff left: ours computes h = f*512.0 first (into s0) and w = f*128.0 second; target the reverse. No change from: w/h declaration order, reading g_1dfbf28 directly instead of f, h statements before w statements. Untried: short/char x/y, a double temp for f, permuter (register/order only, good candidate) [2026-12-13: task_destroy(arg) passes the task explicitly (passthrough census; score unchanged)] */
#include "symbols.h"
#include "challenge.h"

typedef struct { unsigned short a, b, c, d; unsigned char e; char pad[3]; } T353890;
typedef struct { char p0; signed char st; char pad[0x12]; int cnt; } S353890;
typedef struct { S353890 *s; } A353890;

extern T353890 g_3d97b4[];
extern char s_405580[];
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern void FUN_00302f50(int, int, int, int, int, int, int, int, int, int, int, int, int);
extern int pad_readButtons(int, int, int);

/* FUN_00353890 0x353890, 880 bytes */
void FUN_00353890(void *arg)
{
    S353890 *s;
    T353890 *t;
    float f;
    int v;
    unsigned int w, h;
    int x, y;

    if (g_1dde810 & 8) {
        task_destroy(arg);
        return;
    }
    s = *(S353890 **)((char *)arg + 0x10);
    switch (s->st) {
    case 0:
        FUN_00302ea0(0, 224 - g_1dde7e0 / 2, -22497, 640, g_1dde7e0, 0, 0, 32, 32, 160, 0, 65);
        v = g_1dde7e0 + 3;
        g_1dde7e0 = v;
        if (v > 128)
            s->st++;
        break;
    case 1:
        FUN_00302ea0(0, 160, -22497, 640, 128, 0, 0, 32, 32, 160, 0, 65);
        s->cnt++;
        if (s->cnt >= 301 || pad_readButtons(g_9e9720, 0, 0x2000)) {
            if (!(g_1d4d918 & 0x100) && !(g_1d4d918 & 0x10000)) {
                challenge_resetUiState();
                g_1dde7e0 = 0;
                task_create(challenge_closeBarsTask, s_405580, 0, 0, 0);
            }
            s->st++;
        }
        break;
    case 2:
        FUN_00302ea0(0, 160, -22497, 640, 128, 0, 0, 32, 32, 160, 0, 65);
        break;
    }
    if (g_challenge.b0b & 1)
        t = &g_3d97b4[0];
    else
        t = &g_3d97b4[1];
    if (g_1dfbf28 > 1.0f)
        g_1dfbf28 = g_1dfbf28 - 0.05f;
    else
        g_1dfbf28 = 1.0f;
    f = g_1dfbf28;
    h = f * 512.0;
    y = 240 - (int)h / 2;
    w = f * 128.0;
    x = 320 - (int)w / 2;
    FUN_00302f50(x, y - 16, -22477, w, h, t->a, t->b, t->c, t->d, (unsigned char)g_1dde7e8, 0, t->e, 90);
    v = g_1dde7e8 + 8;
    g_1dde7e8 = v;
    if (v > 255)
        g_1dde7e8 = 255;
}
