/* NON-MATCHING best attempt: best 94.3%: target keeps redundant andi 0xffff on pad/pad2 (s3/s2 int, masked after call and again at use) and the g_4159a0 store tail differs; ushort/int vars with & 0xFFFF all get masks folded (44 bytes short). Tried int/ushort, callee int/ushort, chained b01 store, decl order. */
#include "symbols.h"

typedef struct Pick {
    unsigned char side;
    signed char sel;
    signed char lock;
} Pick;

typedef struct PickTask {
    char pad[0x10];
    Pick *pick;
} PickTask;

extern PickTask *g_415c28[];
extern unsigned short g_415960;
extern unsigned char g_4159a0[];
extern int FUN_00171b30(int a, int b);
extern void FUN_0014e3f0(int a, int b);
extern int FUN_00351290(void);
extern int FUN_00351300(void);

/* FUN_00137710 0x137710, 1168 bytes */
void FUN_00137710(PickTask *task)
{
    int tbl[3][2] = { { 1, 2 }, { 0, 2 }, { 0, 1 } };
    Pick *p = task->pick;
    Side *s = &g_sides[p->side];
    unsigned short pad2;
    unsigned short pad;
    int t;

    if (p->lock >= 0) {
        if (s->b0a == 1) {
            if (!(s->b50 & 2)) {
                if (g_gameMode == 8) {
                    if (p->side == g_9e9748) {
                        pad = FUN_00171b30(p->side, 2) & 0xFFFF;
                        pad2 = FUN_00171b30(p->side, 1) & 0xFFFF;
                    } else if (g_415c28[p->side ^ 1]->pick->lock != 0) {
                        pad = FUN_00171b30(p->side ^ 1, 2) & 0xFFFF;
                        pad2 = FUN_00171b30(p->side ^ 1, 1) & 0xFFFF;
                    } else {
                        pad = 0;
                        pad2 = 0;
                    }
                } else {
                    pad = FUN_00171b30(p->side, 2) & 0xFFFF;
                    pad2 = FUN_00171b30(p->side, 1) & 0xFFFF;
                }
                if (g_415960 != 0)
                    pad = 0x100;
                t = pad & 0xFFFF;
                if (t & 0x1F00) {
                    s->b50 |= 2;
                    s->b01 = p->sel;
                    FUN_0014e3f0(0x138, 0);
                    if (pad2 & 0xFFFF & 0x2000)
                        s->b02 = 1;
                } else {
                    if (t & 1) {
                        p->sel--;
                        FUN_0014e3f0(0x125, 0);
                    } else if (t & 2) {
                        p->sel++;
                        FUN_0014e3f0(0x125, 0);
                    } else if (pad2 & 0xFFFF & 0x2000) {
                        p->sel = tbl[p->sel][(int)(2.0f * rand_unitFloat())];
                        FUN_0014e3f0(0x125, 0);
                    }
                    if (p->sel < 0)
                        p->sel = g_sides[p->side].b05 - 1;
                    if (p->sel >= g_sides[p->side].b05)
                        p->sel = 0;
                    g_4159a0[p->side] = p->sel;
                }
            } else if (g_gameMode == 0xD) {
                if (p->lock != 1 && FUN_00351290() != 0) {
                    p->lock = 1;
                    g_4159a0[p->side] = p->sel = s->b01;
                }
            } else {
                p->lock = 1;
                g_4159a0[p->side] = p->sel = s->b01;
            }
        } else if (g_gameMode == 0xD) {
            if (p->lock != 1 && FUN_00351300() != 0) {
                p->lock = 1;
                g_4159a0[p->side] = p->sel = s->b01;
            }
        } else {
            if (p->lock == 0) {
                if (g_sides[p->side].b05 != 1)
                    s->b01 = (int)(6.0f * (3.0f * rand_unitFloat())) % 3;
                else
                    s->b01 = 0;
            }
            p->lock = 1;
            g_4159a0[p->side] = p->sel = s->b01;
        }
    }
}
