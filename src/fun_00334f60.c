#include "symbols.h"
extern void FUN_0032ff70(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void FUN_00330010(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void FUN_00335420();
extern void FUN_00331760();
extern int FUN_00336520(int a, int b);
extern int FUN_00336af0(unsigned short a, char b);
extern unsigned char g_3d2288[];
extern void FUN_0032fcd0(void);
typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { signed char t; signed char pad; short x; short y; } MEnt;
typedef struct { int pad[4]; MEnt *e; } Arg;
extern void FUN_00330220(Arg *);
extern void FUN_00302ae0(char *, int, int);
extern void FUN_00302ba0(char *, int, int, int);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern char g_3d1ac0[];
extern char g_3d1ad8[];
extern char g_3d1ae4[];
extern char g_3d1afc[];
extern Col g_3d1acc;
extern Col g_3d1af0;
extern char g_3d2230[];
void FUN_00334f60(void);
void FUN_00335250(Arg *arg);

/* FUN_00334f60 0x334F60, 752 bytes */
void FUN_00334f60(void)
{
    switch (g_1dde818) {
    case 0:
        FUN_0032fcd0();
        g_1dde808 = g_1dde800;
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 7) {
            switch (g_1dde7c8) {
            case 0:
                g_1dde7c8++;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                FUN_0032ff70(FUN_00335250, 0, g_1dde7c8, -288, g_1dde7c8 * 32 + 192, 32);
                g_1dde7c8++;
                break;
            case 6:
                FUN_00330010(FUN_00335250, 1, 6, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2))
            g_1dde818++;
        g_1dde7d0++;
        break;
    case 2:
        g_1dde808 = (signed char)FUN_00336520((signed char)g_1dde808, 6);
        if (FUN_00336af0(0x2000, 3)) {
            g_1dde818 = 3;
            if (g_1dde808 == 5)
                g_1dde818 = 4;
            g_1dde810 = 0;
        } else if (FUN_00336af0(0x4000, 3)) {
            g_1dde818 = 4;
            g_1dde810 = 0;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380((int)FUN_00335420);
            g_1dde820 = g_3d2288[g_1dde808];
            g_1dde818 = 0;
            g_1dde800 = 0;
        }
        break;
    case 4:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380((int)FUN_00331760);
            g_1dde820 = 1;
            g_1dde800 = 5;
            g_1dde7f8 = 0;
            g_1dde818 = 0;
        }
        break;
    }
}
/* FUN_00335250 0x335250, 464 bytes */
void FUN_00335250(Arg *arg)
{
    MEnt *e;
    int x, y, s;
    volatile Col *c;

    FUN_00330220(arg);
    e = arg->e;
    x = e->x;
    y = e->y;
    switch (e->t) {
    case 0:
        FUN_00302ae0(g_3d2230, x, y);
        return;
    case 1: case 2: case 3: case 4: case 5: case 6:
        s = 192;
        if (e->t == 7) s = 64;
        if (g_1dde808 == e->t - 1) {
            FUN_00302ae0(g_3d1ae4, x, y);
            c = (volatile Col *)&g_3d1af0;
            FUN_00302ea0(x + 32, y - 16, -22477, s, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
            FUN_00302ae0(g_3d1afc, x + 32 + s, y);
        } else {
            FUN_00302ba0(g_3d1ac0, x, y, 160);
            c = (volatile Col *)&g_3d1acc;
            FUN_00302ea0(x + 32, y - 16, -22477, s, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
            FUN_00302ba0(g_3d1ad8, x + 32 + s, y, 160);
        }
        FUN_00302ae0(g_3d2230 + e->t * 12, x, y);
        break;
    }
}
