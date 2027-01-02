#include "symbols.h"
typedef struct Pa { unsigned char b0; signed char b1; int w4; } Pa;
typedef struct Pb { unsigned char b0; signed char b1; signed char b2; } Pb;
typedef struct Pc { unsigned char b0; signed char b1; short pad2; short s4; short s6; int f8; } Pc;
typedef struct Pd {
    int w0, w4, w8, wc, w10, w14;
    int pad18;
    int w1c, w20;
    int pad24;
    short s28, s2a;
    int w2c;
} Pd;
typedef struct Pe {
    unsigned char b0; signed char b1; short pad2; short s4; short s6; int f8;
    char pad0c[0x90 - 0xc];
    short s90; unsigned char b92;
} Pe;
extern Task *g_415c20[2];
extern Task *g_415c28[2];
extern Task *g_415c00[2];
extern Task *g_415c08[2];
extern Task *g_415c30[2][3];
extern Task *g_415c48;
extern Task *g_415c4c;
extern unsigned char g_4158c0;
extern unsigned char g_4158b8;
extern unsigned char g_415d28;
extern unsigned char g_1dcf360;
extern signed char g_4158a1;
extern short g_415960;
extern short g_415970;
extern short g_415972;
extern char s_3dc640[];
extern char s_3dc650[];
extern char s_3dc658[];
extern char s_3dc668[];
extern char s_3dc678[];
extern char s_3dc688[];
typedef struct TData {
    unsigned char b0;          /* 0x00 */
    signed char   b1;          /* 0x01 */
    unsigned char pad2[2];
    short         h4;          /* 0x04 */
    short         h6;          /* 0x06 */
    int           w8;          /* 0x08 */
    int           wc, w10, w14, w18;
    int           w1c, w20, w24;
    short         h28, h2a;
    int           w2c;
    unsigned char pad30[0x90 - 0x30];
    short         h90;
    unsigned char b92;
} TData;
typedef struct T3 {
    int i, j, n, m1, m2, v, w18, w1c, w20, w24;
    short h28, h2a;
    int w2c;
} T3;
extern void scene_LeaderSelectSideDirectorTask(void);
extern void scene_LeaderSelectCursorTask(void);
extern int director_isCtrlDone(int, int);
extern void side_resetByMode(void);
void scene_LeaderSelectDirectorLoop(void);
void scene_LeaderSelectNoCursorDirectorLoop(void);

/* scene_LeaderSelectDirectorLoop 0x136040, 2400 bytes */
/* desc: loads leader select assets and creates the LSelLine and LSelCorsol tasks */
void scene_LeaderSelectDirectorLoop(void)
{
    int A[6][3] = { {0x34, 0, 0}, {0x96, 0x96, 0}, {0x96, 0x34, 0x96},
                    {0x1BC, 0, 0}, {0x15A, 0x15A, 0}, {0x15A, 0x1BC, 0x15A} };
    int B[6][3] = { {0x89, 0, 0}, {0x20, 0xF1, 0}, {0x20, 0x89, 0xF1},
                    {0x89, 0, 0}, {0x20, 0xF1, 0}, {0x20, 0x89, 0xF1} };
    int D1[2][3] = { {2, 3, 4}, {0x1F, 0x20, 0x21} };
    int D2[2][3] = { {0x45, 0x49, 0x49}, {0x4B, 0x4F, 0x4F} };
    int C[2][3][3] = { { {1, 1, 1}, {0, 2, 0}, {0, 1, 2} },
                       { {4, 4, 4}, {3, 5, 3}, {3, 4, 5} } };
    Task *t;
    int s, i;

    switch (g_4158c0) {
    case 0:
        side_resetByMode();
        gfx_setFadeColors(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        director_resetSlots();
        director_createCtrlTask(0, 1, 0);
        director_createCtrlTask(0x3C, 1, 0);
        director_createCtrlTask(0x51, 1, 0);
        director_createCtrlTask(D1[0][g_sides[0].b05 - 1], 1, 0);
        director_createCtrlTask(D1[1][g_sides[1].b05 - 1], 1, 0);
        if (((signed char *)g_4158a0)[0] == 0)
            director_createCtrlTask(D2[0][g_sides[0].b05 - 1], 1, 0);
        if (g_4158a1 == 0)
            director_createCtrlTask(D2[1][g_sides[1].b05 - 1], 1, 0);
        g_4158c0 = 1;
        break;
    case 1:
        if (!director_isCtrlDone(D1[0][g_sides[0].b05 - 1], 0))
            break;
        if (!director_isCtrlDone(D1[1][g_sides[1].b05 - 1], 0))
            break;
        g_4158c0 = g_4158c0 + 1;
    case 2:
        director_createCtrlTask(89, 1, 0);
        g_415d28 = 1;
        g_1dcf360 = 0;
        task_create(scene_LeaderSelectCharaLoadTask, s_3dc640, 13, 0, 0);
        g_4158c0 = g_4158c0 + 1;
    case 3:
        if (!director_isCtrlDone(89, 0))
            break;
        director_killAllTasks();
        g_4158c0 = 0x10;
    case 0x10:
        director_createCtrlTask(1, 1, 0);
        director_createCtrlTask(0x3D, 1, 0);
        director_createCtrlTask(0x52, 1, 0);
        if (g_gameMode == 13)
            net_resetTimeout();
        {
            Task *t0;
            Pa *pa;
            t0 = task_create(scene_LeaderSelectSideDirectorTask, s_3dc650, 10, 12, 0);
            pa = t0->work;
            pa->b0 = 0;
            pa->b1 = 0;
            pa->w4 = 0;
            g_415c20[pa->b0] = t0;
            t0 = task_create(scene_LeaderSelectSideDirectorTask, s_3dc650, 10, 12, 0);
            pa = t0->work;
            pa->b0 = 1;
            pa->b1 = 0;
            pa->w4 = 0;
            g_415c20[pa->b0] = t0;
        }
        {
            Task *t0;
            Pb *pb;
            t0 = task_create(scene_LeaderSelectCursorTask, s_3dc658, 11, 3, 0);
            pb = t0->work;
            pb->b0 = 0;
            pb->b1 = 0;
            pb->b2 = -1;
            g_415c28[pb->b0] = t0;
            t0 = task_create(scene_LeaderSelectCursorTask, s_3dc668, 11, 3, 0);
            pb = t0->work;
            pb->b0 = 1;
            pb->b1 = 0;
            pb->b2 = -1;
            g_415c28[pb->b0] = t0;
        }
        {
            Task *t0;
            Pc *pc;
            t0 = task_create(scene_LeaderSelectSideSpritesTask, s_3dc640, 12, 0x90, 0);
            pc = t0->work;
            pc->b0 = 0;
            pc->b1 = -1;
            pc->s4 = 0;
            pc->s6 = 0;
            pc->f8 = 0x41200000;
            g_415c00[pc->b0] = t0;
            t0 = task_create(scene_LeaderSelectSideSpritesTask, s_3dc678, 12, 0x90, 0);
            pc = t0->work;
            pc->b0 = 1;
            pc->b1 = -1;
            pc->s4 = 0;
            pc->s6 = 0;
            pc->f8 = 0x41200000;
            g_415c00[pc->b0] = t0;
        }
        for (s = 0; s < 2; s++) {
            for (i = 0; i < g_sides[s].b05; i++) {
                Pd *p;
                int r = s * 3 + (g_sides[s].b05 - 1);
                t = task_create(scene_LeaderSelectMemberTask, s_3dc650, 13, 0xB4, 0);
                p = (Pd *)t->work;
                p->w0 = s;
                p->w4 = i;
                p->w8 = s + 1;
                p->wc = -1;
                p->w10 = -1;
                p->w14 = C[s][g_sides[s].b05 - 1][i];
                p->s28 = A[r][i];
                p->s2a = B[r][i];
                p->w2c = 0x41200000;
                p->w1c = 0xFF;
                p->w20 = -1;
                g_415c30[p->w0][p->w4] = t;
            }
        }
        {
            Task *t0;
            Pe *pe;
            t0 = task_create(scene_LeaderSelectSideCtrlTask, s_3dc688, 14, 0x94, 0);
            pe = t0->work;
            pe->b0 = 0;
            pe->b1 = -1;
            pe->s4 = 3;
            pe->s6 = 0x18F;
            pe->f8 = 0x41700000;
            pe->b92 = 0;
            pe->s90 = 0xF8;
            g_415c48 = t0;
            t0 = task_create(scene_LeaderSelectSideCtrlTask, s_3dc688, 14, 0x94, 0);
            pe = t0->work;
            pe->b0 = 1;
            pe->b1 = -1;
            pe->s4 = 0x185;
            pe->s6 = 0x18F;
            pe->f8 = 0x41700000;
            pe->b92 = 2;
            pe->s90 = 0xF8;
            g_415c4c = t0;
        }
        {
            Task *t0;
            Pc *pc;
            t0 = task_create(scene_LeaderSelectChoiceCtrlTask, s_3dc688, 15, 0x90, 0);
            pc = t0->work;
            pc->b0 = 0;
            pc->b1 = 0;
            pc->s4 = 0xE0;
            pc->s6 = 0x199;
            pc->f8 = 0x41700000;
            g_415c08[pc->b0] = t0;
            t0 = task_create(scene_LeaderSelectChoiceCtrlTask, s_3dc688, 15, 0x90, 0);
            pc = t0->work;
            pc->b0 = 1;
            pc->b1 = 0;
            pc->s4 = 0x156;
            pc->s6 = 0x199;
            pc->f8 = 0x41700000;
            g_415c08[pc->b0] = t0;
            g_4158c0 = 0x20;
        }
    case 0x20:
        if (g_gameMode == 13) {
            g_415972 = g_415972 - 1;
            if (g_415972 < 0) {
                g_415972 = 60;
                g_415970 = g_415970 - 1;
            }
            if (g_415970 < 0) {
                g_415960 = 1;
                g_415970 = 0;
            }
        }
        {
        int cnt = 0;
        for (i = 0; i < 2; i++) {
            if (((Pc *)g_415c20[i]->work)->b1 == 0x30)
                cnt++;
        }
        if (cnt == 2)
            g_4158c0 = 0x30;
        }
        break;
    case 0x30:
        g_4158b8 = 1;
        break;
    }
}
/* scene_LeaderSelectNoCursorDirectorLoop 0x1369A0, 1808 bytes */
/* desc: Leader select director loop used when playStyle is not 0: creates the side and member tasks but no leader cursor, sets
 * both leaders to 0xFF and sets the done flag. */
void scene_LeaderSelectNoCursorDirectorLoop(void)
{
    int tabC[6][3] = { 0x34, 0, 0, 0x96, 0x96, 0, 0x96, 0x34, 0x96, 0x1bc, 0, 0, 0x15a, 0x15a, 0, 0x15a, 0x1bc, 0x15a };
    int tabB[6][3] = { 0x89, 0, 0, 0x20, 0xf1, 0, 0x20, 0x89, 0xf1, 0x89, 0, 0, 0x20, 0xf1, 0, 0x20, 0x89, 0xf1 };
    int tabA[6] = { 2, 3, 4, 0x1f, 0x20, 0x21 };
    int tabD[6] = { 0x45, 0x49, 0x49, 0x4b, 0x4f, 0x4f };
    int tabE[2][3][3] ={ 1, 1, 1, 0, 2, 0, 0, 1, 2, 4, 4, 4, 3, 5, 3, 3, 4, 5 };
    int i, j;
    Side *sd;
    int i3;
    int k;
    int n;
    int (*q)[3];
    Task *t;
    TData *d;
    T3 *e;

    switch (g_4158c0) {
    case 0:
        side_resetByMode();
        gfx_setFadeColors(0xffffff, 0xffffff, 0xffffff);
        director_resetSlots();
        director_createCtrlTask(0, 1, 0);
        director_createCtrlTask(0x3c, 1, 0);
        director_createCtrlTask(0x51, 1, 0);
        director_createCtrlTask(tabA[g_sides[0].b05 - 1], 1, 0);
        director_createCtrlTask(tabA[g_sides[1].b05 + 2], 1, 0);
        if (((signed char *)g_4158a0)[0] == 0) {
            director_createCtrlTask(tabD[g_sides[0].b05 - 1], 1, 0);
        }
        if (((signed char *)g_4158a0)[1] == 0) {
            director_createCtrlTask(tabD[g_sides[1].b05 + 2], 1, 0);
        }
        g_4158c0 = 1;
        return;
    case 1:
        if (director_isCtrlDone(tabA[g_sides[0].b05 - 1], 0) && director_isCtrlDone(tabA[g_sides[1].b05 + 2], 0)) {
            g_4158c0++;
        case 2:
            director_killAllTasks();
            g_4158c0 = 0x10;
            g_415d28 = 1;
            g_1dcf360 = 0;
            task_create(scene_LeaderSelectCharaLoadTask, s_3dc640, 13, 0, 0);
        case 16:
            director_createCtrlTask(1, 1, 0);
            director_createCtrlTask(0x3d, 1, 0);
            director_createCtrlTask(0x52, 1, 0);
            t = task_create(scene_LeaderSelectSideSpritesTask, s_3dc640, 12, 0x90, 0);
            d = t->work;
            d->b0 = 0;
            d->b1 = -1;
            d->h4 = 0;
            d->h6 = 0;
            d->w8 = 0x41200000;
            g_415c00[d->b0] = t;
            t = task_create(scene_LeaderSelectSideSpritesTask, s_3dc678, 12, 0x90, 0);
            d = t->work;
            d->b0 = 1;
            d->b1 = -1;
            d->h4 = 0;
            d->h6 = 0;
            d->w8 = 0x41200000;
            g_415c00[d->b0] = t;
            for (i = 0, sd = g_sides, i3 = 0, q = tabE[0]; i < 2; i++, sd++, i3 += 3, q += 3) {
                j = 0;
                if (j < (n = sd->b05)) {
                k = 0;
                do {
                    t = task_create(scene_LeaderSelectMemberTask, s_3dc650, 13, 0xb4, 0);
                    e = (T3 *)t->work;
                    e->i = i;
                    e->j = j;
                    e->n = i + 1;
                    e->m1 = -1;
                    e->m2 = -1;
                    e->v = *(int *)((char *)q + sd->b05 * 12 + k - 12);
                    e->h28 = *(int *)((char *)tabC[i3 + (n - 1)] + k);
                    e->h2a = *(int *)((char *)tabB[i3 + (n - 1)] + k);
                    e->w2c = 0x3f99999a;
                    e->w1c = 0xff;
                    e->w20 = -1;
                    g_415c30[e->i][e->j] = t;
                    j++;
                    k += 4;
                } while (j < (n = sd->b05));
                }
            }
            t = task_create(scene_LeaderSelectSideCtrlTask, s_3dc688, 14, 0x94, 0);
            d = t->work;
            d->b0 = 0;
            d->b1 = -1;
            d->h4 = 3;
            d->h6 = 0x18f;
            d->w8 = 0x41700000;
            d->b92 = 0;
            d->h90 = 0xf8;
            g_415c48 = t;
            t = task_create(scene_LeaderSelectSideCtrlTask, s_3dc688, 14, 0x94, 0);
            d = t->work;
            d->b0 = 1;
            d->b1 = -1;
            d->h4 = 0x185;
            d->h6 = 0x18f;
            d->w8 = 0x41700000;
            d->b92 = 2;
            d->h90 = 0xf8;
            g_415c4c = t;
            t = task_create(scene_LeaderSelectChoiceCtrlTask, s_3dc688, 15, 0x90, 0);
            d = t->work;
            d->b0 = 0;
            d->b1 = 0;
            d->h4 = 0xe0;
            d->h6 = 0x199;
            d->w8 = 0x41700000;
            g_415c08[d->b0] = t;
            t = task_create(scene_LeaderSelectChoiceCtrlTask, s_3dc688, 15, 0x90, 0);
            d = t->work;
            d->b0 = 1;
            d->b1 = 0;
            d->h4 = 0x156;
            d->h6 = 0x199;
            d->w8 = 0x41700000;
            g_415c08[d->b0] = t;
            g_sides[0].b01 = 0xff;
            g_sides[1].b01 = 0xff;
            g_4158c0 = 0x20;
        case 32:
            g_4158b8 = 1;
        }
        return;
    }
}
