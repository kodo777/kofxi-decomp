/* NON-MATCHING best attempt: best 94.8%: 89.3 -> 94.8, size now equal (1968), explain 177 -> 84 differing words. What helped: (1) c/a/b are real initialised local int arrays (like sibling hud_stockCtrlTask), not float-struct copies with casts, and NO opt_propagation pragma; (2) fl = member[m].m10 read BEFORE v = a[..], which makes the first half of cases 1/0x11/0x21 exact; (3) plain for loop with c[..][b[..][i]][i]. A real match needs fn.py start --rodata 0x35DBC0 0x35DC54 (own templates, neighbours 0x137710/0x13A500 own the adjacent ranges; g_35dbc0/g_35dc10/g_35dc30 then become unused); the unit was built without it, so objdiff also counts template symbol names. Left: only the c[id][b[b05-1][m]][k] lookup, 4 times (3 cases + loop): target creates/colours the c row base (id*36+sp) in v1 and the b index chain in v0, ours the reverse. No change (84 words, identical code): row pointer local int (*row)[3] = c[id], index local n, cell pointer local (propagation folds all three). Worse: those locals with opt_propagation off 94.7%, 16 bytes too long. unsigned char m drops the andi 0xff; int m with (unsigned char)m at the b index keeps it. Not tried: a static inline helper taking (id, m) as unsigned char (would explain the andi 0xff on m and on p->id in the loop), row/index locals used more than once */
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
