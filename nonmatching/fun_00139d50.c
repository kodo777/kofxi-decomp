/* NON-MATCHING best attempt: best 94.8%: no gain, same code as before (84 differing words), size equal (1968). Built with --rodata 0x35DBC0 0x35DC54 (works, use it again). Left: only the c[id][b[b05-1][m]][k] lookup, 4 times: target makes the c row base (id*36+sp, v1) before the b index chain (v0), ours after it. Ruled out this time with explain: static inline helpers taking unsigned char id and m, in 3 forms (whole lookup, whole lookup with row and n locals, b index only): same lookup differences as the plain expression, and 2 words longer in total. Earlier attempts: row pointer, index and cell locals fold away; opt_propagation off is worse. PREPARED BUT NEVER COMPILED (tool-call limit), in build/scratch/d50_v1.c, macros L1 L5 L8-L15, one shape per case so one explain run tests four: pointer arithmetic, swapped subscript n[row], c as struct {int n[3][3];}[2] or struct {int n[3];}[2][3], index through the reused variable v, flat int index, row pointer advanced with +=. explain --src shares one work directory per address: do not run it in parallel */
#include "symbols.h"

typedef struct { int pad[4]; signed char *q; } E10;
extern E10 *g_415c48[];
extern E10 *g_415c18[];
extern int director_isCtrlDone(int a, int b);

typedef struct { unsigned char id; signed char st; short pad; int t4; int v8; } P;

/* FUN_00139d50 0x139D50, 1968 bytes */
void FUN_00139d50(int *arg0)
{
    int c[2][3][3] = {
        { {0x1c, 0x1d, 0x1e}, {0x16, 0x17, 0x18}, {0x19, 0x1a, 0x1b} },
        { {0x39, 0x3a, 0x3b}, {0x33, 0x34, 0x35}, {0x36, 0x37, 0x38} }
    };
    int a[2][3] = { {0x0d, 0x0f, 0x12}, {0x2a, 0x2c, 0x2f} };
    int b[3][3] = { {1, 1, 1}, {0, 2, 0}, {0, 1, 2} };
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
            fl = g_sides[p->id].member[m].m10;
            v = a[p->id][g_sides[p->id].b05 - 1];
            director_createCtrlTask(v, 1, 0);
            p->v8 = v;
            if (fl & 0x80)
                director_createCtrlTask(c[p->id][b[g_sides[p->id].b05 - 1][(unsigned char)m]][0], 1, 0);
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
            fl = g_sides[p->id].member[m].m10;
            v = a[p->id][g_sides[p->id].b05 - 1];
            director_createCtrlTask(v, 1, 0);
            p->v8 = v;
            if (fl & 0x80)
                director_createCtrlTask(c[p->id][b[g_sides[p->id].b05 - 1][(unsigned char)m]][1], 1, 0);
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
            fl = g_sides[p->id].member[m].m10;
            v = a[p->id][g_sides[p->id].b05 - 1];
            director_createCtrlTask(v, 1, 0);
            p->v8 = v;
            if (fl & 0x80)
                director_createCtrlTask(c[p->id][b[g_sides[p->id].b05 - 1][(unsigned char)m]][2], 1, 0);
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
        v = a[p->id][g_sides[p->id].b05 - 1];
        director_createCtrlTask(v, 1, 0);
        p->v8 = v;
        for (i = 0; i < g_sides[p->id].b05; i++)
            director_createCtrlTask(c[p->id][b[g_sides[p->id].b05 - 1][(&g_sides[p->id].b28)[i]]][i], 1, 0);
        p->st++;
    case 0x41:
        if (director_isCtrlDone(p->v8, 0))
            p->st = 0x50;
        break;
    case 0x50:
        break;
    }
}
