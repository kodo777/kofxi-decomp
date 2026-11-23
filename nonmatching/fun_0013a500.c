/* NON-MATCHING best attempt: best 90.3%: (70.1->87.0) g_gameMode==0xD if/else flipped in the step>=b05 block (target falls through to ==0xD path) + strided &g_sides[0].b28+side*0x248 for the random-pick SLOT via a perm[r] pointer; (87.0->90.3) pick blocks use 2-D view ((unsigned char (*)[sizeof(Side)])&g_sides[0].b28)[side][step] so side*0x248 is CSE'd with the b05 read (explicit *0x248 or *sizeof(Side) is not CSE'd). Remaining: array-init prologue scheduling (target lh btn into t1/t0 after col ptr setup), and pick-block scheduling of g_sides+0x28/0x15c lui/step load (ours 8 bytes longer). 3 attempts */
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
extern unsigned int FUN_00171be0(int, int);
extern void FUN_0014e3f0(int, int);
extern int  FUN_00351390(void);
extern int  FUN_00351420(void);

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
                        s2 = FUN_00171be0(t->side, 1);
                        v3 = FUN_00171be0(t->side, 1);
                    } else if (g_415c18[t->side ^ 1]->task->mode3) {
                        s2 = FUN_00171be0(t->side ^ 1, 2);
                        v3 = FUN_00171be0(t->side ^ 1, 1);
                    } else {
                        s2 = 0;
                        v3 = 0;
                    }
                } else {
                    s2 = FUN_00171be0(t->side, 1);
                    v3 = FUN_00171be0(t->side, 1);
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
                        unsigned char c = col[last][0];
                        SLOTP(t->side, t->step) = c;
                        MEMB(t->side, c) = t->step | s0;
                        t->mask |= 1;
                        FUN_0014e3f0(0x126, 0);
                        t->step = t->step + 1;
                        return;
                    }
                }
                if ((s2 & 0x200) && !(t->mask & 2)) {
                    if (btn[last] & 0x200) {
                        unsigned char c = col[last][1];
                        SLOTP(t->side, t->step) = c;
                        MEMB(t->side, c) = t->step | s0;
                        t->mask |= 2;
                        FUN_0014e3f0(0x126, 0);
                        t->step = t->step + 1;
                        return;
                    }
                }
                if ((s2 & 0x400) && !(t->mask & 4)) {
                    if (btn[last] & 0x400) {
                        unsigned char c = col[last][2];
                        SLOTP(t->side, t->step) = c;
                        MEMB(t->side, c) = t->step | s0;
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
                if (t->mode3 != 1 && FUN_00351390()) {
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
            if (t->mode3 != 1 && FUN_00351420()) {
                FUN_0014e3f0(0x126, 0);
                t->mode3 = 1;
                t->step = 3;
            }
        } else {
            t->mode3 = 1;
            if (t->step < g_sides[t->side].b05) {
                int r;
                unsigned char a, b, c;
                if (g_sides[t->side].b05 == 1)
                    r = 0;
                else
                    r = (int)(6.0f * (6.0f * rand_unitFloat())) % 6;
                {
                    unsigned char *q = perm[r];
                    a = q[0];
                    b = q[1];
                    c = q[2];
                }
                SLOT(t->side, 0) = a;
                g_sides[t->side].member[a].m10 = 0;
                SLOT(t->side, 1) = b;
                g_sides[t->side].member[b].m10 = 1;
                SLOT(t->side, 2) = c;
                g_sides[t->side].member[c].m10 = 2;
                FUN_0014e3f0(0x126, 0);
            }
            t->step = 3;
        }
    }
}
