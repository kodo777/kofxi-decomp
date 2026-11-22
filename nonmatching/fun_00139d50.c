/* NON-MATCHING best attempt: best 87.7%: P struct for task (id,st,t4,v8) + 2D macro views C/A/B and no tid local fixed the frame (0x100, s0-s4 now right; was 0x110); separate case 0x32 before 0x40 fixed dispatch order; case 1: 'if (q[3] != 0) st=0x30 else 0x10' fixes beqzl, int m + (unsigned char)m index gives target andi. TODO: apply the same flip/int-m to cases 0x11/0x21; remaining diffs are scheduling/regs in case bodies (target computes c-base tid*36+sp before b05 load, m*4 first in fl branch) and 0x40 loop regs */
#include "symbols.h"

typedef struct { int pad[4]; signed char *q; } E10;
extern E10 *g_415c48[];
extern E10 *g_415c18[];
extern int FUN_00323b40(int a, int b);

typedef struct { float f[18]; } TC;
typedef struct { float f[6]; } TA;
typedef struct { float f[9]; } TB;

typedef struct { unsigned char id; signed char st; short pad; int t4; int v8; } P;

#define C(t, b, k) (((int (*)[3][3])&c)[t][b][k])
#define A(t, k) (((int (*)[3])&a)[t][k])
#define B(n, m) (((int (*)[3])&b)[n][m])

/* FUN_00139d50 0x139D50, 1968 bytes */
void FUN_00139d50(int *arg0)
{
    TC c = *(TC *)g_35dbc0;
    TA a = *(TA *)g_35dc10;
    TB b = *(TB *)g_35dc30;
    P *p = (P *)arg0[4];
    signed char *q;
    int i, v;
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
            FUN_00323890(v, 1, 0);
            p->v8 = v;
            if (fl & 0x80)
                FUN_00323890(C(p->id, B(g_sides[p->id].b05 - 1, (unsigned char)m), 0), 1, 0);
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
            FUN_00323890(v, 1, 0);
            p->v8 = v;
            if (fl & 0x80)
                FUN_00323890(C(p->id, B(g_sides[p->id].b05 - 1, m), 1), 1, 0);
            if (q[3] == 0)
                p->st = 0x20;
            else
                p->st = 0x30;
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
            FUN_00323890(v, 1, 0);
            p->v8 = v;
            if (fl & 0x80)
                FUN_00323890(C(p->id, B(g_sides[p->id].b05 - 1, m), 2), 1, 0);
            p->st = 0x30;
        }
        break;
    case 0x30:
        g_415c48[p->id]->q[1] = 0x40;
        p->st++;
    case 0x31:
        if (FUN_00323b40(p->v8, 0))
            p->st++;
        break;
    case 0x32:
        break;
    case 0x40:
        v = A(p->id, g_sides[p->id].b05 - 1);
        FUN_00323890(v, 1, 0);
        p->v8 = v;
        for (i = 0; i < g_sides[p->id].b05; i++)
            FUN_00323890(C(p->id, B(g_sides[p->id].b05 - 1, (&g_sides[p->id].b28)[i]), i), 1, 0);
        p->st++;
    case 0x41:
        if (FUN_00323b40(p->v8, 0))
            p->st = 0x50;
        break;
    case 0x50:
        break;
    }
}
