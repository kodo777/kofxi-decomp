/* NON-MATCHING best attempt: best 99.7%: instructions now identical (all remaining objdiff rows are rodata names @5..@13 vs D_0035D870..D_0035D950); image differs only because the unit was started without --rodata. Next: fn.py start 0x136040 --rodata 0x35D870 0x35D998 (templates A@35D870 B@35D8C0 D1@35D910 D2@35D930 C@35D950, check end vs next data) and fn.py check. Fixed this round: n not a named local (cond/r use g_sides[s].b05 directly), decl order int s,i, separate int cnt in a block for final count loop reusing i. */
#include "symbols.h"

typedef struct Tk { char pad[0x10]; void *p; } Tk;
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

extern Tk *g_415c20[2];
extern Tk *g_415c28[2];
extern Tk *g_415c00[2];
extern Tk *g_415c08[2];
extern Tk *g_415c30[2][3];
extern Tk *g_415c48;
extern Tk *g_415c4c;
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

extern Tk *task_create(void *fn, char *name, int a, int b, int c);
extern void FUN_00137260(void);
extern void FUN_00137710(void);
extern void FUN_00138c50(void);
extern void FUN_001380f0(void);
extern void FUN_00137ba0(void);
extern void FUN_00137fc0(void);
extern void FUN_0032d410(void);
extern void FUN_00322b60(void);
extern void FUN_003236d0(void);
extern int FUN_00323b40(int, int);
extern void FUN_00350d80(void);
extern void side_resetByMode(void);

/* FUN_00136040 0x136040, 2400 bytes */
void FUN_00136040(void)
{
    int A[6][3] = { {0x34, 0, 0}, {0x96, 0x96, 0}, {0x96, 0x34, 0x96},
                    {0x1BC, 0, 0}, {0x15A, 0x15A, 0}, {0x15A, 0x1BC, 0x15A} };
    int B[6][3] = { {0x89, 0, 0}, {0x20, 0xF1, 0}, {0x20, 0x89, 0xF1},
                    {0x89, 0, 0}, {0x20, 0xF1, 0}, {0x20, 0x89, 0xF1} };
    int D1[2][3] = { {2, 3, 4}, {0x1F, 0x20, 0x21} };
    int D2[2][3] = { {0x45, 0x49, 0x49}, {0x4B, 0x4F, 0x4F} };
    int C[2][3][3] = { { {1, 1, 1}, {0, 2, 0}, {0, 1, 2} },
                       { {4, 4, 4}, {3, 5, 3}, {3, 4, 5} } };
    Tk *t;
    int s, i;

    switch (g_4158c0) {
    case 0:
        side_resetByMode();
        gfx_setFadeColors(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        FUN_00322b60();
        FUN_00323890(0, 1, 0);
        FUN_00323890(0x3C, 1, 0);
        FUN_00323890(0x51, 1, 0);
        FUN_00323890(D1[0][g_sides[0].b05 - 1], 1, 0);
        FUN_00323890(D1[1][g_sides[1].b05 - 1], 1, 0);
        if (((signed char *)g_4158a0)[0] == 0)
            FUN_00323890(D2[0][g_sides[0].b05 - 1], 1, 0);
        if (g_4158a1 == 0)
            FUN_00323890(D2[1][g_sides[1].b05 - 1], 1, 0);
        g_4158c0 = 1;
        break;
    case 1:
        if (!FUN_00323b40(D1[0][g_sides[0].b05 - 1], 0))
            break;
        if (!FUN_00323b40(D1[1][g_sides[1].b05 - 1], 0))
            break;
        g_4158c0 = g_4158c0 + 1;
    case 2:
        FUN_00323890(89, 1, 0);
        g_415d28 = 1;
        g_1dcf360 = 0;
        task_create(FUN_0032d410, s_3dc640, 13, 0, 0);
        g_4158c0 = g_4158c0 + 1;
    case 3:
        if (!FUN_00323b40(89, 0))
            break;
        FUN_003236d0();
        g_4158c0 = 0x10;
    case 0x10:
        FUN_00323890(1, 1, 0);
        FUN_00323890(0x3D, 1, 0);
        FUN_00323890(0x52, 1, 0);
        if (g_gameMode == 13)
            FUN_00350d80();
        {
            Tk *t0;
            Pa *pa;
            t0 = task_create(FUN_00137260, s_3dc650, 10, 12, 0);
            pa = t0->p;
            pa->b0 = 0;
            pa->b1 = 0;
            pa->w4 = 0;
            g_415c20[pa->b0] = t0;
            t0 = task_create(FUN_00137260, s_3dc650, 10, 12, 0);
            pa = t0->p;
            pa->b0 = 1;
            pa->b1 = 0;
            pa->w4 = 0;
            g_415c20[pa->b0] = t0;
        }
        {
            Tk *t0;
            Pb *pb;
            t0 = task_create(FUN_00137710, s_3dc658, 11, 3, 0);
            pb = t0->p;
            pb->b0 = 0;
            pb->b1 = 0;
            pb->b2 = -1;
            g_415c28[pb->b0] = t0;
            t0 = task_create(FUN_00137710, s_3dc668, 11, 3, 0);
            pb = t0->p;
            pb->b0 = 1;
            pb->b1 = 0;
            pb->b2 = -1;
            g_415c28[pb->b0] = t0;
        }
        {
            Tk *t0;
            Pc *pc;
            t0 = task_create(FUN_00138c50, s_3dc640, 12, 0x90, 0);
            pc = t0->p;
            pc->b0 = 0;
            pc->b1 = -1;
            pc->s4 = 0;
            pc->s6 = 0;
            pc->f8 = 0x41200000;
            g_415c00[pc->b0] = t0;
            t0 = task_create(FUN_00138c50, s_3dc678, 12, 0x90, 0);
            pc = t0->p;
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
                t = task_create(FUN_001380f0, s_3dc650, 13, 0xB4, 0);
                p = (Pd *)t->p;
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
            Tk *t0;
            Pe *pe;
            t0 = task_create(FUN_00137ba0, s_3dc688, 14, 0x94, 0);
            pe = t0->p;
            pe->b0 = 0;
            pe->b1 = -1;
            pe->s4 = 3;
            pe->s6 = 0x18F;
            pe->f8 = 0x41700000;
            pe->b92 = 0;
            pe->s90 = 0xF8;
            g_415c48 = t0;
            t0 = task_create(FUN_00137ba0, s_3dc688, 14, 0x94, 0);
            pe = t0->p;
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
            Tk *t0;
            Pc *pc;
            t0 = task_create(FUN_00137fc0, s_3dc688, 15, 0x90, 0);
            pc = t0->p;
            pc->b0 = 0;
            pc->b1 = 0;
            pc->s4 = 0xE0;
            pc->s6 = 0x199;
            pc->f8 = 0x41700000;
            g_415c08[pc->b0] = t0;
            t0 = task_create(FUN_00137fc0, s_3dc688, 15, 0x90, 0);
            pc = t0->p;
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
            if (((Pc *)g_415c20[i]->p)->b1 == 0x30)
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
