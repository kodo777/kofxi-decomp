/* NON-MATCHING best attempt: best 92.4%: i init not hoisted to top (s5 move placed after blez), a0 lw ordering in loop head, t1 temp regs (a5 vs t1) in 2nd loop, 3rd loop a0/a1 swap and g_9b4080 base ordering, fade chain bnezl vs beqzl order. Tried decl order permutations, Ob struct, field-wise copy, switch vs if chain, unsigned short f in Ent9bb860 (kept) */
#include "symbols.h"

extern float math_fabsf(float x);
extern int FUN_00183ad0(void *p);
extern signed char g_9b4070[];
extern signed char g_9b4080[];

typedef struct Ob {
    short x, y;
    char p1[6];
    short xa;
    char p2[2];
    short xe;
    char p3[2];
    short x12;
    char p4[0x28];
    short x3c;
    char p5[0x12];
    int d50;
    char p6[0x43c];
    unsigned int f490;
    char p7[0xa4];
    unsigned int f538;
    char p8[0xa0];
    char *o5dc;
    char p9[0xc];
    short s5ec, s5ee;
} Ob;

#define F(p, o, T) (*(T *)((char *)(p) + (o)))

/* FUN_0017f2d0 0x17F2D0, 1120 bytes */
void FUN_0017f2d0(void)
{
    signed char col = -2;
    int found = 0;
    int i = 0;
    Ob *a;
    Ob *b;
    Ob *last = 0;
    unsigned char n = 0;
    Ent9bb860 *e;

    if (g_9bb858 > 0) {
        i = 0;
        e = g_9bb860;
        do {
            a = (Ob *)e->a;
            b = (Ob *)e->b;
            if (a == 0 || b == 0 || !(e->d & 0x300) || a == last)
                break;
            last = a;
            if (!(e->d & 0xc00)) {
                unsigned int k = (b->f538 & 0xf0000) >> 16;
                if (k == 4) {
                    float x = math_fabsf(a->d50);
                    if (x < math_fabsf(b->d50)) {
                        short v = a->x + (short)(b->d50 - a->d50);
                        a->x = v;
                        a->xe = v;
                        a->x3c = a->x;
                        a->x12 = a->x;
                        a->xa = a->x;
                    } else {
                        float y = math_fabsf(b->d50);
                        if (y < math_fabsf(a->d50)) {
                            short v = b->x + (short)(a->d50 - b->d50);
                            b->x = v;
                            b->xe = v;
                            b->x3c = b->x;
                            b->x12 = b->x;
                            b->xa = b->x;
                        }
                    }
                    a->d50 = 0;
                    b->d50 = 0;
                } else if (!(a->f490 & 0x2000)) {
                    if (k == 0 || FUN_00183ad0(b) == 2) {
                        a->x = a->x + (short)b->d50;
                        b->d50 = 0;
                    }
                }
            }
            if (!((unsigned short)e->f & 0x2040)) {
                e->f = 0;
            } else {
                int j;
                for (j = 0; j < i; j++) {
                    if (!!(unsigned short)g_9bb860[j].f) {
                        g_9bb860[j].a = e->a;
                        g_9bb860[j].b = e->b;
                        g_9bb860[j].c = e->c;
                        g_9bb860[j].d = e->d;
                        g_9bb860[j].e = e->e;
                        g_9bb860[j].f = e->f;
                        e->f = 0;
                        break;
                    }
                }
                n = j + 1;
                if ((unsigned short)g_9bb860[j].f & 0x2000) {
                    g_9bb860[j].f &= 0xdfff;
                    g_9bb860[j].f &= 0xffbf;
                }
            }
            i++;
            e++;
        } while (i < g_9bb858);
    }
    for (i = 0; i < g_9b4060; i++) {
        Ob *o = (Ob *)g_9b3fe0[i];
        char *t = F(F(o->o5dc, 0x1c, char *), 0x10, char *);
        if (F(t, 0x8c, unsigned char) & 2) {
            o->x = F(t, 0, short) + o->s5ec;
            o->y = F(t, 2, short) - o->s5ee;
        } else {
            o->x = F(t, 0, short) - o->s5ec;
            o->y = F(t, 2, short) - o->s5ee;
        }
    }
    for (i = 0; i < 4; i++) {
        if (g_9b4070[i] > 0) {
            col = g_9b4080[i * 0x24];
            found = 1;
            break;
        }
    }
    if (found) {
        if (col == 0)
            gfx_setFadeColors(0xff000000, 0xff000000, 0xff000000);
        else if (col == 1)
            gfx_setFadeColors(-1, -1, -1);
        else if (col == 2)
            gfx_setFadeColors(0xffff0000, 0xffff0000, 0xffff0000);
    }
    g_9bb858 = n;
    g_9b4060 = 0;
}
