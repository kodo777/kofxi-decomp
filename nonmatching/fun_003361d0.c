/* NON-MATCHING best attempt: best ~0%: not compared; blocked by infra. 6-entry jump table at 0x4049d0 (24 bytes) is followed directly by g_4049e8 (used by FUN_00336d50); --rodata needs 16-aligned END so the range swallows g_4049e8 (link error), CW pads table to 32 (MATCHING-TIPS rodata note). C draft saved (switch on e->t, 6 cases). */
#include "symbols.h"

typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { signed char t; signed char pad; short x; short y; } MEnt;
typedef struct { int pad[4]; MEnt *e; } Arg;

extern void FUN_00330220(Arg *);
extern void FUN_00302ae0(char *, int, int);
extern void FUN_00302cb0(char *, int, int, int, int);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern char g_3d1b10[];
extern char g_3d1e80[];
extern char g_3d1ce4[];
extern char g_3d1cfc[];
extern Col g_3d1cf0;
extern unsigned char g_9db288;

/* FUN_003361d0 0x3361D0, 464 bytes */
void FUN_003361d0(Arg *arg)
{
    char *b = g_3d1b10;
    MEnt *e;
    int x, y;
    volatile Col *c;

    FUN_00330220(arg);
    e = arg->e;
    x = e->x;
    y = e->y;
    switch (e->t) {
    case 0:
        FUN_00302ae0(b + 0x270, x, y);
        break;
    case 1:
        FUN_00302ae0(b + 0x288, x - 64, y);
        break;
    case 2:
        FUN_00302ae0(b + 0x27c, x - 64, y);
        break;
    case 3:
        FUN_00302ae0(b + 0x294, x - 160, y);
        FUN_00302ae0(b + 0x288, x - 64, y);
        FUN_00302ae0(b + 0x60, x, y);
        FUN_00302ae0(b + g_3d1e80[g_9db288] * 12, x + 32, y);
        break;
    case 5:
        FUN_00302ae0(b + 0x6c, x, y);
        FUN_00302cb0(g_3d1ce4, x, y, -22488, 160);
        c = (volatile Col *)&g_3d1cf0;
        FUN_00302ea0(x + 32, y - 16, -22488, 64, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
        FUN_00302cb0(g_3d1cfc, x + 96, y, -22488, 160);
        break;
    case 4:
        FUN_00302ae0(b + 0x78, x, y);
        break;
    }
}
