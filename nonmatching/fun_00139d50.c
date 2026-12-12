/* NON-MATCHING best attempt: best 89.3% (1968 = 1968 bytes): blez delay slot now matches by rule 1 (own block): 'i = 0;' before 'if (b05 > 0) { j = 0; do {...} while (++i < b05); }' puts move s2,zero in the slot and move s1,zero at the loop head (j=0 inside the if was the fix; both inits before the if hoists s2=0 far up, 89.1%; byte-offset j += 4 form loses both slots, 88.9%). Remaining (not a delay-slot rule break, scheduling/regalloc): loop body computes &g_sides[id] (a1) and c-row base before the lbu 0x28 with 'move a2,zero' early and 'li a1,1' in the jal slot, ours has li a1,1 early and a2=0 in the slot (argument materialisation order); case bodies 1/0x11/0x21 still load fl (lb) before v (lw 0x8c) and compute tid*72*8 c-base later than target. Kept #pragma opt_propagation off. */
#include "symbols.h"

typedef struct { int pad[4]; signed char *q; } E10;
extern E10 *g_415c48[];
extern E10 *g_415c18[];
extern int director_isCtrlDone(int a, int b);

typedef struct { float f[18]; } TC;
typedef struct { float f[6]; } TA;
typedef struct { float f[9]; } TB;

typedef struct { unsigned char id; signed char st; short pad; int t4; int v8; } P;

#define C(t, b, k) (((int (*)[3][3])&c)[t][b][k])
#define A(t, k) (((int (*)[3])&a)[t][k])
#define B(n, m) (((int (*)[3])&b)[n][m])

/* FUN_00139d50 0x139D50, 1968 bytes */
#pragma push
#pragma opt_propagation off
void FUN_00139d50(int *arg0)
{
    TC c = *(TC *)g_35dbc0;
    TA a = *(TA *)g_35dc10;
    TB b = *(TB *)g_35dc30;
    P *p = (P *)arg0[4];
    signed char *q;
    int i, j, v;
    int m;
    signed char fl;

    switch (p->st) {
    case 0:
        g_415c48[p->id]->q[1] = 0x10;
        p->st++;
    case 1:
        q = g_415c18[p->id]->q;
        if (q[1] > 0) {
            p->t4 = 0;
            m = g_sides[p->id].b28;
            v = A(p->id, g_sides[p->id].b05 - 1);
            fl = g_sides[p->id].member[m].m10;
            director_createCtrlTask(v, 1, 0);
            p->v8 = v;
            if (fl & 0x80)
                director_createCtrlTask(C(p->id, B(g_sides[p->id].b05 - 1, (unsigned char)m), 0), 1, 0);
            if (q[3] != 0)
                p->st = 0x30;
            else
                p->st = 0x10;
        }
        break;
    case 0x10:
        g_415c48[p->id]->q[1] = 0x20;
        p->st++;
    case 0x11:
        q = g_415c18[p->id]->q;
        if (q[1] >= 2) {
            p->t4 = 0;
            m = g_sides[p->id].b29;
            v = A(p->id, g_sides[p->id].b05 - 1);
            fl = g_sides[p->id].member[m].m10;
            director_createCtrlTask(v, 1, 0);
            p->v8 = v;
            if (fl & 0x80)
                director_createCtrlTask(C(p->id, B(g_sides[p->id].b05 - 1, (unsigned char)m), 1), 1, 0);
            if (q[3] != 0)
                p->st = 0x30;
            else
                p->st = 0x20;
        }
        break;
    case 0x20:
        g_415c48[p->id]->q[1] = 0x30;
        p->st++;
    case 0x21:
        if (g_415c18[p->id]->q[1] >= 3) {
            p->t4 = 0;
            m = g_sides[p->id].b2a;
            v = A(p->id, g_sides[p->id].b05 - 1);
            fl = g_sides[p->id].member[m].m10;
            director_createCtrlTask(v, 1, 0);
            p->v8 = v;
            if (fl & 0x80)
                director_createCtrlTask(C(p->id, B(g_sides[p->id].b05 - 1, (unsigned char)m), 2), 1, 0);
            p->st = 0x30;
        }
        break;
    case 0x30:
        g_415c48[p->id]->q[1] = 0x40;
        p->st++;
    case 0x31:
        if (director_isCtrlDone(p->v8, 0))
            p->st++;
        break;
    case 0x32:
        break;
    case 0x40:
        v = A(p->id, g_sides[p->id].b05 - 1);
        director_createCtrlTask(v, 1, 0);
        p->v8 = v;
        i = 0;
        if (g_sides[p->id].b05 > 0) {
            j = 0;
            do {
                director_createCtrlTask(*(int *)(j + (char *)&C(p->id, B(g_sides[p->id].b05 - 1, (&g_sides[p->id].b28)[i]), 0)), 1, 0);
                j += 4;
            } while (++i < g_sides[p->id].b05);
        }
        p->st++;
    case 0x41:
        if (director_isCtrlDone(p->v8, 0))
            p->st = 0x50;
        break;
    case 0x50:
        break;
    }
}
#pragma pop
