/* NON-MATCHING best attempt: best 95.7%: all matches except f5e8 select (n==0x3c ? g_35e9f8 : g_35ea00 at 0x5e8). Target layout: beq s0,0x3c->then; else path 'b L2' with lui in delay slot, then-block lui/addiu e9f8/b/sw, L2: addiu ea00/sw. Tried if(n==0x3c)/else, if(n!=0x3c)/else, ternaries both ways, g_35e9f8+8, temp ptr; none reproduce */
#include "symbols.h"

typedef struct S15A5A0 {
    short f0;               /* 0x0 */
    short f2;               /* 0x2 */
    float f4;               /* 0x4 */
    unsigned char b8;       /* 0x8 */
    char pad9[0x8c - 9];
    unsigned char b8c;      /* 0x8C */
    char pad8d[0xdc - 0x8d];
    unsigned dc;            /* 0xDC */
    char pade0[0xf2 - 0xe0];
    unsigned short ff2;     /* 0xF2 */
    char padf4[0x268 - 0xf4];
    char f268[0x5e0 - 0x268];
    short f5e0;             /* 0x5E0 */
    char pad5e2[6];
    void *f5e8;             /* 0x5E8 */
} S15A5A0;

extern Task *fx_createEffectTask(Task *, int, void *, int, int, int);
extern int fx_applyFacingOffset(S15A5A0 *, short *, short *);
extern void actor_requestSpriteAnim(int, void *);
extern char g_35e9f8[];
extern char g_35ea00[];

Task *FUN_0015a5a0(int a0, Task *o, short *q)
{
    Task *r;
    S15A5A0 *s = ((S15A5A0 *)o->work);
    short x;
    short y;
    x = q[0];
    y = q[4];
    if (!fx_applyFacingOffset(s, &x, &y))
        return 0;
    r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
    if (r) {
        S15A5A0 *t = ((S15A5A0 *)r->work);
        unsigned d;
        void *p;
        int n = a0 & 0xff;
        actor_requestSpriteAnim((unsigned char)(n - 6), t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x10000;
        t->dc = d;
        t->b8c &= 0xfd;
        t->b8c |= (s->b8c & 2);
        if (n != 0x3c)
            p = g_35ea00;
        else
            p = g_35e9f8;
        t->f5e8 = p;
        t->f0 = x;
        t->f2 = 0x2a0;
        t->b8 = 10;
        t->f4 = gfx_nextObjDepth(t->dc, t->b8);
        t->ff2 = 0xffff;
        t->f5e0 = 0;
    }
    return r;
}
