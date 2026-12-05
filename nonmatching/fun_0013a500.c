/* NON-MATCHING best attempt: best 98.3%: (90.7->96.6->98.3) #pragma opt_unpromotetypes on at file top (+5.9) and the random-pick block written with q=perm[r] and q[0..2] used directly (no a/b/c locals) (+1.7; pick block now identical). Remaining: (1) 3x 'MEMB(...) = t->step | s0': target lb a2,0x1(s1), ours lbu under unpromotetypes; '(int)t->step | s0' no change, next try a signed char/int local or s0 typed signed char, or push/pop the pragma off around these statements; (2) prologue btn[] init: target lui a1 for btn1, lh btn0->t1, lh btn1->t0, then sh both; ours interleaves sh after each lh; (3) btn-scan loop regs t1-t3 vs ours a5-a7 (regs 8-11 vs 12-15) */
#pragma opt_unpromotetypes on
#include "symbols.h"
#include "../include/scene.h"

typedef struct PickTask {
    unsigned char side;
    signed char   step;
    unsigned char mask;
    signed char   mode3;
    unsigned char sel4;
} PickTask;

typedef struct PickObj {
    char      pad[0x10];
    PickTask *task;
} PickObj;

extern unsigned short g_415960;
extern PickObj       *g_415c18[];
extern void FUN_0014e3f0(int, int);

#define SLOT(i, n) (((unsigned char *)((char *)&g_sides[0].b28 + (i) * sizeof(Side)))[n])
#define SLOTP(i, n) (((unsigned char (*)[sizeof(Side)])&g_sides[0].b28)[i][n])
#define MEMB(i, c) (g_sides[i].member[c].m10)

/* FUN_0013a500 0x13A500, 2288 bytes */
void FUN_0013a500(PickObj *obj)
{
    unsigned short btn[3] = { 0x200, 0x500, 0x700 };
    unsigned short s2;
    PickTask *t;
    unsigned short v3;
    int n;
    int s0 = 0;
    unsigned char col[3][3] = { {0,0,0}, {0,1,0}, {1,2,0} };
    unsigned char perm[6][3] = { {0,1,2}, {0,2,1}, {1,0,2}, {1,2,0}, {2,0,1}, {2,1,0} };

    t = obj->task;
    if (g_sides[t->side].b0a == 1) {
        if (t->step < g_sides[t->side].b05) {
            if (g_sides[t->side].b05 == 1) {
                s2 = btn[2];
            } else {
                if (g_gameMode == 8) {
                    if (t->side == g_9e9748) {
                        s2 = pad_getSlotInputPracticeSwap(t->side, 1);
                        v3 = pad_getSlotInputPracticeSwap(t->side, 1);
                    } else if (g_415c18[t->side ^ 1]->task->mode3) {
                        s2 = pad_getSlotInputPracticeSwap(t->side ^ 1, 2);
                        v3 = pad_getSlotInputPracticeSwap(t->side ^ 1, 1);
                    } else {
                        s2 = 0;
                        v3 = 0;
                    }
                } else {
                    s2 = pad_getSlotInputPracticeSwap(t->side, 1);
                    v3 = pad_getSlotInputPracticeSwap(t->side, 1);
                }
                if (v3 & 0x1000)
                    s0 = 0x80;
                if ((v3 & 0x2000) && (s2 & 0x700) && t->mask == 0) {
                    t->sel4 = (int)(6.0f * (6.0f * rand_unitFloat())) % 6;
                    t->sel4 |= 0x80;
                }
                if (g_415960)
                    s2 = btn[2];
            }
            n = g_sides[t->side].b05;
            {
                unsigned short last = n - 1;
                if (t->sel4 & 0x80) {
                    unsigned char *p = perm[t->sel4 & 0x7f];
                    unsigned short *bp = &btn[last];
                    int i = 0;
                    do {
                        switch (*p) {
                        case 0:
                            if (!(t->mask & 1) && (*bp & 0x100))
                                s2 = 0x100;
                            break;
                        case 1:
                            if (!(t->mask & 2) && (*bp & 0x200))
                                s2 = 0x200;
                            break;
                        case 2:
                            if (!(t->mask & 4) && (*bp & 0x400))
                                s2 = 0x400;
                            break;
                        }
                        i++;
                        p++;
                    } while (i < 3);
                }
                if ((s2 & 0x100) && !(t->mask & 1)) {
                    if (btn[last] & 0x100) {
                        SLOTP(t->side, t->step) = col[last][0];
                        MEMB(t->side, col[last][0]) = (int)t->step | s0;
                        t->mask |= 1;
                        FUN_0014e3f0(0x126, 0);
                        t->step = t->step + 1;
                        return;
                    }
                }
                if ((s2 & 0x200) && !(t->mask & 2)) {
                    if (btn[last] & 0x200) {
                        SLOTP(t->side, t->step) = col[last][1];
                        MEMB(t->side, col[last][1]) = (int)t->step | s0;
                        t->mask |= 2;
                        FUN_0014e3f0(0x126, 0);
                        t->step = t->step + 1;
                        return;
                    }
                }
                if ((s2 & 0x400) && !(t->mask & 4)) {
                    if (btn[last] & 0x400) {
                        SLOTP(t->side, t->step) = col[last][2];
                        MEMB(t->side, col[last][2]) = (int)t->step | s0;
                        t->mask |= 4;
                        FUN_0014e3f0(0x126, 0);
                        t->step = t->step + 1;
                        return;
                    }
                }
            }
        }
        if (t->step >= g_sides[t->side].b05) {
            if (g_sides[t->side].b05 == 1) {
                g_sides[t->side].b28 = 0;
                g_sides[t->side].b29 = 1;
                g_sides[t->side].b2a = 2;
                g_sides[t->side].member[0].m10 = 0;
                g_sides[t->side].member[1].m10 = 1;
                g_sides[t->side].member[2].m10 = 2;
            }
            if (g_gameMode == 0xD) {
                if (t->mode3 != 1 && net_sendOrderSelect()) {
                    t->mode3 = 1;
                    t->step = 3;
                }
            } else {
                t->mode3 = 1;
                t->step = 3;
            }
        }
    } else {
        if (g_gameMode == 0xD) {
            if (t->mode3 != 1 && net_recvOrderSelect()) {
                FUN_0014e3f0(0x126, 0);
                t->mode3 = 1;
                t->step = 3;
            }
        } else {
            t->mode3 = 1;
            if (t->step < g_sides[t->side].b05) {
                int r;
                unsigned char *q;
                if (g_sides[t->side].b05 != 1)
                    r = (int)(6.0f * (6.0f * rand_unitFloat())) % 6;
                else
                    r = 0;
                q = perm[r];
                SLOT(t->side, 0) = q[0];
                g_sides[t->side].member[q[0]].m10 = 0;
                SLOT(t->side, 1) = q[1];
                g_sides[t->side].member[q[1]].m10 = 1;
                SLOT(t->side, 2) = q[2];
                g_sides[t->side].member[q[2]].m10 = 2;
                FUN_0014e3f0(0x126, 0);
            }
            t->step = 3;
        }
    }
}
