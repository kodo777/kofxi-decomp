/* NON-MATCHING best attempt: best 96.3%: constants 128.0/512.0 evaluated in swapped order (ours 512*f first, target 128*f first; decl/statement/operand order didn't change it), and sw-in-delay-slot with slti at for g_1dde7e0 += 3 / g_1dde7e8 += 8 not reproduced; switch layout needed case order 0,1,2 in source */
#include "symbols.h"
#include "challenge.h"

typedef struct { unsigned short a, b, c, d; unsigned char e; char pad[3]; } T353890;
typedef struct { char p0; signed char st; char pad[0x12]; int cnt; } S353890;
typedef struct { S353890 *s; } A353890;

extern T353890 g_3d97b4[];
extern char s_405580[];
extern void task_create(void (*)(int), char *, int, int, int);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern void FUN_00302f50(int, int, int, int, int, int, int, int, int, int, int, int, int);
extern int FUN_001a3420(int, int, int);

/* FUN_00353890 0x353890, 880 bytes */
void FUN_00353890(void *arg)
{
    S353890 *s;
    T353890 *t;
    float f;
    int v;
    unsigned int h, w;

    if (g_1dde810 & 8) {
        FUN_00155ca0();
        return;
    }
    s = *(S353890 **)((char *)arg + 0x10);
    switch (s->st) {
    case 0:
        FUN_00302ea0(0, 224 - g_1dde7e0 / 2, -22497, 640, g_1dde7e0, 0, 0, 32, 32, 160, 0, 65);
        if ((g_1dde7e0 += 3) >= 129)
            s->st++;
        break;
    case 1:
        FUN_00302ea0(0, 160, -22497, 640, 128, 0, 0, 32, 32, 160, 0, 65);
        s->cnt++;
        if (s->cnt >= 301 || FUN_001a3420(g_9e9720, 0, 0x2000)) {
            if (!(g_1d4d918 & 0x100) && !(g_1d4d918 & 0x10000)) {
                FUN_00352210();
                g_1dde7e0 = 0;
                task_create(FUN_00353ce0, s_405580, 0, 0, 0);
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
    w = f * 128.0;
    h = f * 512.0;
    FUN_00302f50(320 - (int)w / 2, 240 - (int)h / 2 - 16, -22477, w, h, t->a, t->b, t->c, t->d, (unsigned char)g_1dde7e8, 0, t->e, 90);
    if ((g_1dde7e8 += 8) >= 256)
        g_1dde7e8 = 255;
}
