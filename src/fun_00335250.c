#include "symbols.h"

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
