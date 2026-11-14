/* NON-MATCHING best attempt: best 99.9%: only register temps differ in case-1 block (target lw v1,0xdc(s3)/andi v1 and lhu v1/andi v0; ours a1 and v0), jump-table reloc name; t=r->p declared first, switch(k) with case 1 + default needed, dc&0x40000 */
#include "symbols.h"
#include "sidework.h"

typedef struct S157f40 {
    short x;
    short y;
    char pad4[0x8c - 4];
    unsigned char b8c;
    char pad8d[0xdc - 0x8d];
    unsigned dc;
    char pade0[0xea - 0xe0];
    unsigned short ea;
    char padec[0xf2 - 0xec];
    unsigned short f2;
    char padf4[0x268 - 0xf4];
    int w268;
    char pad26c[0x5e0 - 0x26c];
    unsigned short s5e0;
    char pad5e2[0x5e8 - 0x5e2];
    void *p5e8;
    char pad5ec[0x60a - 0x5ec];
    unsigned short h60a;
} S157f40;
typedef struct R157f40 { char pad[0x10]; S157f40 *p; } R157f40;
typedef struct P157f40 {
    short x;
    char pad2[6];
    short y;
    char pad0a[6];
    unsigned char b10;
    char pad11[7];
    unsigned char b18;
} P157f40;

extern R157f40 *FUN_00164aa0(void *, int, void *, int, int, int);
extern void FUN_0015c600(void);
extern void FUN_0015ef60(int, void *);
extern void FUN_0014e3f0(int, void *);
extern char D_35E920[];

/* FUN_00157f40 0x157F40, 736 bytes */
R157f40 *FUN_00157f40(int a0, R157f40 *c, P157f40 *p)
{
    R157f40 *r;
    S157f40 *s = c->p;
    r = FUN_00164aa0(c, 0, FUN_0015c600, 0, 0, 0);
    if (r) {
        S157f40 *t = r->p;
        unsigned char k = p->b18;
        short x = p->x;
        short y = p->y;
        unsigned char b = p->b10;
        switch (k) {
        case 1: {
            R157f40 *o;
            FUN_0015ef60(0x48, &t->w268);
            FUN_0014e3f0(309, 0);
            o = (R157f40 *)g_sideWork[(s->dc & 0xc) >> 2].i00;
            if (o) {
                S157f40 *q = o->p;
                unsigned h = q->h60a;
                if (h & 0x100) {
                    if ((s->dc & 0xff) == 1)
                        q->s5e0 |= 0x8000;
                }
                g_sideWork[(s->dc & 0xc) >> 2].i00 = 0;
            }
            break;
        }
        default:
            if ((b & 3) == 3)
                FUN_0015ef60(17, &t->w268);
            else
                FUN_0015ef60((unsigned short)((b & 3) + 15), &t->w268);
            if (s->ea == 0x1c) {
                FUN_0014e3f0(769, s);
            } else {
                switch (b) {
                case 0: FUN_0014e3f0(286, 0); break;
                case 1: FUN_0014e3f0(286, 0); break;
                case 2: FUN_0014e3f0(287, 0); break;
                case 3: FUN_0014e3f0(287, 0); break;
                case 4: FUN_0014e3f0(286, 0); break;
                case 5: FUN_0014e3f0(286, 0); break;
                case 6: FUN_0014e3f0(287, 0); break;
                case 7: FUN_0014e3f0(287, 0); break;
                }
            }
        }
        t->x = x;
        t->y = y;
        t->dc = s->dc & 0x3f;
        t->dc = t->dc | 0x40000;
        t->p5e8 = D_35E920;
        t->b8c &= 0xfd;
        t->b8c |= s->b8c & 2;
        t->f2 = 0xffff;
        t->s5e0 = 0;
    }
    g_sideWork[(s->dc & 0xc) >> 2].i00 = (int)r;
    return r;
}
