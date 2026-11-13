/* NON-MATCHING best attempt: best 99.5%: only the switch value lands in a0 (ours) instead of a1 (target), shifting the jump-table sequence registers; tried decl order of x/y/i, int j = e->id temp, i = id-2 forms. Needs --rodata 0x4047e0 0x404820 */
#include "symbols.h"

typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { signed char id; char pad; short x; short y; char pad2[0x16]; int f; } SelEnt;

extern void FUN_00330220(void);
extern void FUN_00302ae0(void *, int, int);
extern void FUN_00302cb0(void *, int, int, int, int);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern char g_3d1ef0[];
extern unsigned char g_3d20c8[];
extern unsigned char g_9cb250[];
extern Col g_3d207c;
extern char g_3d2088[];

/* FUN_00332f20 0x332F20, 608 bytes */
void FUN_00332f20(int *obj)
{
    char *base = g_3d1ef0;
    SelEnt *e;
    int i, y, x, j;
    volatile Col *c;

    FUN_00330220();
    e = (SelEnt *)obj[4];
    x = e->x;
    y = e->y;
    j = e->id;
    switch (j) {
    case 0:
        FUN_00302ae0(base + 0x120, x, y);
        break;
    case 1:
        if (e->f == 0) {
            FUN_00302ae0(base + 0x12c, x, y);
        } else {
            FUN_00302ae0(base + 0x138, x, y);
        }
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        i = j - 2;
        FUN_00302ae0(base + g_3d20c8[i] * 12, x, y);
        FUN_00302ae0(base + 0x1a4, x + 32, y);
        i = e->id - 2;
        FUN_00302ae0(base + (g_9cb250 + e->f * 9)[i] * 12, x + 64, y);
        break;
    case 10:
        FUN_00302ae0(base + 0xfc, x, y);
        if (g_9cb258[e->f * 9] != 0) {
            FUN_00302ae0(base + 0x108, x + 128, y);
        } else {
            FUN_00302ae0(base + 0x114, x + 128, y);
        }
        break;
    case 12:
        FUN_00302ae0(base + 0x150, x, y);
        FUN_00302cb0(base + 0x180, x, y, -22488, 160);
        c = (volatile Col *)&g_3d207c;
        FUN_00302ea0(x + 32, y - 16, -22488, 64, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
        FUN_00302cb0(g_3d2088, x + 96, y, -22488, 160);
        break;
    default:
        FUN_00302ae0(base + 0x144, x, y);
        break;
    }
}
