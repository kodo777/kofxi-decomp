/* NON-MATCHING best attempt: best 97.9%: same size; tail fixed (g_415c08[d->b0]=t before the byte stores, g_sides b01 stores before g_4158c0=0x20) and i3+(n-1) grouping; only loop s-reg assignment differs: i*3 induction (strength-reduced or explicit i3) gets s6, target s2 (target s0=n s1=off s2=i3 s3=sd s4=j s5=i s6=q; ours sd/j/i/q one lower). Tried before: decl order, explicit Side *sd, byte-offset vars, local int tabs, n in loop cond. Next: permuter, or q/i3 as index into 2D tab arrays */
#include "symbols.h"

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

typedef struct TaskX {
    int pad[4];
    TData *data;
} TaskX;

extern void FUN_0032d410(void);
extern char s_3dc640[];
extern char s_3dc650[];
extern char s_3dc678[];
extern char s_3dc688[];
extern void FUN_00138c50(void);
extern void FUN_001380f0(void);
extern void FUN_00137ba0(void);
extern void FUN_00137fc0(void);
extern void FUN_00322b60(void);
extern int FUN_00323b40(int, int);
extern void FUN_003236d0(void);
extern TaskX *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern TaskX *g_415c00[2];
extern TaskX *g_415c08[2];
extern TaskX *g_415c30[2][3];
extern TaskX *g_415c4c;
extern unsigned char g_1dcf360;
extern unsigned char g_4158c0;
extern unsigned char g_4158b8;
extern TaskX *g_415c48;

/* FUN_001369a0 0x1369A0, 1808 bytes */
void FUN_001369a0(void)
{
    int tabC[18] = { 0x34, 0, 0, 0x96, 0x96, 0, 0x96, 0x34, 0x96, 0x1bc, 0, 0, 0x15a, 0x15a, 0, 0x15a, 0x1bc, 0x15a };
    int tabB[18] = { 0x89, 0, 0, 0x20, 0xf1, 0, 0x20, 0x89, 0xf1, 0x89, 0, 0, 0x20, 0xf1, 0, 0x20, 0x89, 0xf1 };
    int tabA[6] = { 2, 3, 4, 0x1f, 0x20, 0x21 };
    int tabD[6] = { 0x45, 0x49, 0x49, 0x4b, 0x4f, 0x4f };
    int tabE[18] = { 1, 1, 1, 0, 2, 0, 0, 1, 2, 4, 4, 4, 3, 5, 3, 3, 4, 5 };
    int *q;
    int i, j;
    Side *sd;
    int off, n;
    TaskX *t;
    TData *d;
    T3 *e;

    switch (g_4158c0) {
    case 0:
        side_resetByMode();
        gfx_setFadeColors(0xffffff, 0xffffff, 0xffffff);
        FUN_00322b60();
        FUN_00323890(0, 1, 0);
        FUN_00323890(0x3c, 1, 0);
        FUN_00323890(0x51, 1, 0);
        FUN_00323890(tabA[g_sides[0].b05 - 1], 1, 0);
        FUN_00323890(tabA[g_sides[1].b05 + 2], 1, 0);
        if (((signed char *)g_4158a0)[0] == 0) {
            FUN_00323890(tabD[g_sides[0].b05 - 1], 1, 0);
        }
        if (((signed char *)g_4158a0)[1] == 0) {
            FUN_00323890(tabD[g_sides[1].b05 + 2], 1, 0);
        }
        g_4158c0 = 1;
        return;
    case 1:
        if (FUN_00323b40(tabA[g_sides[0].b05 - 1], 0) && FUN_00323b40(tabA[g_sides[1].b05 + 2], 0)) {
            g_4158c0++;
        case 2:
            FUN_003236d0();
            g_4158c0 = 0x10;
            g_415d28 = 1;
            g_1dcf360 = 0;
            task_create(FUN_0032d410, s_3dc640, 13, 0, 0);
        case 16:
            FUN_00323890(1, 1, 0);
            FUN_00323890(0x3d, 1, 0);
            FUN_00323890(0x52, 1, 0);
            t = task_create(FUN_00138c50, s_3dc640, 12, 0x90, 0);
            d = t->data;
            d->b0 = 0;
            d->b1 = -1;
            d->h4 = 0;
            d->h6 = 0;
            d->w8 = 0x41200000;
            g_415c00[d->b0] = t;
            t = task_create(FUN_00138c50, s_3dc678, 12, 0x90, 0);
            d = t->data;
            d->b0 = 1;
            d->b1 = -1;
            d->h4 = 0;
            d->h6 = 0;
            d->w8 = 0x41200000;
            g_415c00[d->b0] = t;
            for (i = 0, sd = g_sides, q = tabE; i < 2; i++, q += 9, sd++) {
                for (j = 0, off = 0; j < (n = sd->b05); j++, off += 4) {
                    t = task_create(FUN_001380f0, s_3dc650, 13, 0xb4, 0);
                    e = (T3 *)t->data;
                    e->i = i;
                    e->j = j;
                    e->n = i + 1;
                    e->m1 = -1;
                    e->m2 = -1;
                    e->v = *(int *)((char *)q + sd->b05 * 12 + off - 12);
                    e->h28 = *(int *)((char *)tabC + ((i * 3 + (n - 1)) * 12 + off));
                    e->h2a = *(int *)((char *)tabB + ((i * 3 + (n - 1)) * 12 + off));
                    e->w2c = 0x3f99999a;
                    e->w1c = 0xff;
                    e->w20 = -1;
                    g_415c30[e->i][e->j] = t;
                }
            }
            t = task_create(FUN_00137ba0, s_3dc688, 14, 0x94, 0);
            d = t->data;
            d->b0 = 0;
            d->b1 = -1;
            d->h4 = 3;
            d->h6 = 0x18f;
            d->w8 = 0x41700000;
            d->b92 = 0;
            d->h90 = 0xf8;
            g_415c48 = t;
            t = task_create(FUN_00137ba0, s_3dc688, 14, 0x94, 0);
            d = t->data;
            d->b0 = 1;
            d->b1 = -1;
            d->h4 = 0x185;
            d->h6 = 0x18f;
            d->w8 = 0x41700000;
            d->b92 = 2;
            d->h90 = 0xf8;
            g_415c4c = t;
            t = task_create(FUN_00137fc0, s_3dc688, 15, 0x90, 0);
            d = t->data;
            d->b0 = 0;
            d->b1 = 0;
            d->h4 = 0xe0;
            d->h6 = 0x199;
            d->w8 = 0x41700000;
            g_415c08[d->b0] = t;
            t = task_create(FUN_00137fc0, s_3dc688, 15, 0x90, 0);
            d = t->data;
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
