/* NON-MATCHING best attempt: best ~85%: structure/dispatch/stack layout of locals right (C int[2][3][3] @0xb0, A @0x90, B @0x60 via float templates g_35dbc0/dc10/dc30); remaining: 0x40-case loop wants i in s2 and 4*i in s1 (we get different induction vars) and one extra s-reg (frame 0x110 vs 0x100) so locals shift by 0x10 and every sp offset differs. Tried macro-int views, 2D casts, hoisting tid outside loop, b05*3-3 folding */
#include "symbols.h"

typedef struct { int pad[4]; signed char *q; } E10;
extern E10 *g_415c48[];
extern E10 *g_415c18[];
extern int FUN_00323b40(int a, int b);

typedef struct { float f[18]; } TC;
typedef struct { float f[6]; } TA;
typedef struct { float f[9]; } TB;

#define ca ((int *)&c)
#define aa ((int *)&a)
#define ba ((int *)&b)

/* FUN_00139d50 0x139D50, 1968 bytes */
void FUN_00139d50(int *arg0)
{
    TC c = *(TC *)g_35dbc0;
    TA a = *(TA *)g_35dc10;
    TB b = *(TB *)g_35dc30;
    unsigned char *p = (unsigned char *)arg0[4];
    signed char *q;
    int tid, i, v, n;
    unsigned char m;
    signed char fl;

    switch (((signed char *)p)[1]) {
    case 0:
        g_415c48[p[0]]->q[1] = 0x10;
        ((signed char *)p)[1]++;
    case 1:
        q = g_415c18[p[0]]->q;
        if (q[1] > 0) {
            *(int *)(p + 4) = 0;
            tid = p[0];
            m = g_sides[tid].b28;
            v = aa[tid * 3 + g_sides[tid].b05 - 1];
            fl = g_sides[tid].member[m].m10;
            FUN_00323890(v, 1, 0);
            *(int *)(p + 8) = v;
            if (fl & 0x80) {
                tid = p[0];
                FUN_00323890(ca[tid * 9 + ba[g_sides[tid].b05 * 3 - 3 +m] * 3 + 0], 1, 0);
            }
            if (q[3] == 0)
                ((signed char *)p)[1] = 0x10;
            else
                ((signed char *)p)[1] = 0x30;
        }
        break;
    case 0x10:
        g_415c48[p[0]]->q[1] = 0x20;
        ((signed char *)p)[1]++;
    case 0x11:
        q = g_415c18[p[0]]->q;
        if (q[1] >= 2) {
            *(int *)(p + 4) = 0;
            tid = p[0];
            m = g_sides[tid].b29;
            v = aa[tid * 3 + g_sides[tid].b05 - 1];
            fl = g_sides[tid].member[m].m10;
            FUN_00323890(v, 1, 0);
            *(int *)(p + 8) = v;
            if (fl & 0x80) {
                tid = p[0];
                FUN_00323890(ca[tid * 9 + ba[g_sides[tid].b05 * 3 - 3 +m] * 3 + 1], 1, 0);
            }
            if (q[3] == 0)
                ((signed char *)p)[1] = 0x20;
            else
                ((signed char *)p)[1] = 0x30;
        }
        break;
    case 0x20:
        g_415c48[p[0]]->q[1] = 0x30;
        ((signed char *)p)[1]++;
    case 0x21:
        if (g_415c18[p[0]]->q[1] >= 3) {
            *(int *)(p + 4) = 0;
            tid = p[0];
            m = g_sides[tid].b2a;
            v = aa[tid * 3 + g_sides[tid].b05 - 1];
            fl = g_sides[tid].member[m].m10;
            FUN_00323890(v, 1, 0);
            *(int *)(p + 8) = v;
            if (fl & 0x80) {
                tid = p[0];
                FUN_00323890(ca[tid * 9 + ba[g_sides[tid].b05 * 3 - 3 +m] * 3 + 2], 1, 0);
            }
            ((signed char *)p)[1] = 0x30;
        }
        break;
    case 0x30:
        g_415c48[p[0]]->q[1] = 0x40;
        ((signed char *)p)[1]++;
    case 0x31:
        if (FUN_00323b40(*(int *)(p + 8), 0))
            ((signed char *)p)[1]++;
        break;
    case 0x40:
        tid = p[0];
        v = aa[tid * 3 + g_sides[tid].b05 - 1];
        FUN_00323890(v, 1, 0);
        *(int *)(p + 8) = v;
        tid = p[0];
        for (i = 0; i < g_sides[p[0]].b05; i++) {
            FUN_00323890(ca[tid * 9 + ba[g_sides[tid].b05 * 3 - 3 + (&g_sides[tid].b28)[i]] * 3 + i], 1, 0);
        }
        ((signed char *)p)[1]++;
    case 0x41:
        if (FUN_00323b40(*(int *)(p + 8), 0))
            ((signed char *)p)[1] = 0x50;
        break;
    case 0x32:
    case 0x50:
        break;
    }
}
