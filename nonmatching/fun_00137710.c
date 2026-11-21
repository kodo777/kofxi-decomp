/* NON-MATCHING best attempt: best 99.4%: explicit return; after the 0x1F00 block, after the g_4159a0 store in the pick body, and after the b50 if/else (94.3->98.9%, gives the unthreaded b end;nop jumps); declaring p/s after pad2/pad (assigned in statements) fixed p=s1 (99.4%). Left: pad/pad2 in s2/s3 swapped (next: swap pad/pad2 decl order), and tbl[p->sel][(int)(2.0f*rand)] addu operand/reg order (v0/v1). */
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
    unsigned short pad2;
    unsigned short pad;
    Pick *p;
    Side *s;
    int t;

    p = task->pick;
    s = &g_sides[p->side];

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
                    return;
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
                    return;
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
            return;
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
