/* NON-MATCHING best attempt: best 94.4%: switch order 0,1,2+default gives right layout; remaining diff is state temp in a0 vs target a1 and else-branch f14/f18 load regs (v0/v1 swapped, bnezl delay slot not filled with lw). Tried if-chain, case order, local decl order, switch(e->state)+state++ */
#include "symbols.h"

extern unsigned short g_3d37b0[][6];
extern void FUN_00302ae0(void *, int, int);
extern void FUN_00302ba0(void *, int, int, int);
extern void FUN_00302e00(void *, int, int, int, int);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

typedef struct SlideEnt {
    signed char type, state;
    short x, y;
    int pad8, f0c, pad10, f14, f18;
} SlideEnt;

/* FUN_0033e790 0x33E790, 688 bytes */
void FUN_0033e790(int *arg)
{
    SlideEnt *e = (SlideEnt *)arg[4];
    int x = e->x;
    int y = e->y;
    int w;
    unsigned short *p;

    switch (e->state) {
    case 0:
        if (e->f0c == 0) {
            x += e->f14;
            if (x >= e->f18) {
                x = e->f18;
                e->state++;
            }
        } else {
            x -= e->f14;
            if (e->f18 >= x) {
                x = e->f18;
                e->state++;
                if (e->type == 3)
                    g_1dde810 |= 2;
            }
        }
        break;
    case 1:
        if (g_1dde818 >= 3)
            e->state++;
        break;
    case 2:
        if (e->f0c == 0) {
            x -= 48;
            if (x < -287) {
                g_1dde810 |= 2;
                FUN_00155ca0();
                return;
            }
        } else {
            x += 48;
            if (x > 640) {
                g_1dde810 |= 2;
                FUN_00155ca0();
                return;
            }
        }
        break;
    default:
        e->x = x;
        goto skip;
    }
    e->x = x;
skip:
    e->y = y;
    w = (e->type == 3) ? 64 : 192;
    if (g_1dde800 == e->type) {
        FUN_00302ae0(g_3d37b0[8], x, y);
        FUN_00302e00(g_3d37b0[9], x + 32, y, w, 32);
        FUN_00302ae0(g_3d37b0[10], x + 32 + w, y);
        FUN_00302ae0(g_3d37b0[e->type], x, y);
    } else {
        FUN_00302ba0(g_3d37b0[5], x, y, 160);
        p = g_3d37b0[6];
        FUN_00302ea0(x + 32, y - 16, -22477, w, 32, p[0], p[1], p[2], p[3], 160, 0, 1);
        FUN_00302ba0(g_3d37b0[7], x + 32 + w, y, 160);
        FUN_00302ae0(g_3d37b0[e->type], x, y);
    }
}
