/* NON-MATCHING best attempt: best 92.7%: registers all match; only first-call arg setup differs (target emits 'move a1,zero; move t1,s4' and puts 'addiu a2,%lo(fx_scriptTask)' in the jal delay slot, ours emits addiu first and delays move t1,s4; scheduler tie on source order, same pattern as 0x15adc0). Declaring locals s,r,x,y before assigning fixed the s1-s3 colouring (91.6->92.7%); short x/y with short params and a typed function-pointer param did not change the order. Untried: a2 via a local fn pointer, other types for arg 2. */
#include "symbols.h"

typedef struct {
    char pad0[4];
    float f4;               /* 0x4 */
    unsigned char b8;       /* 0x8 */
    char pad9[0xd3];
    unsigned int dc;        /* 0xDC */
    char pade0[0x12];
    unsigned short f0f2;    /* 0xF2 */
    char padf4[0x174];
    int f268;               /* 0x268 */
    char pad26c[0x374];
    short f5e0;             /* 0x5E0 */
    char pad5e2[6];
    void *f5e8;             /* 0x5E8 */
} S15AEA0;

extern Task *fx_createEffectTask(Task *, int, void (*)(void *), short, short, void *);
extern void actor_requestSpriteAnim(int, int *);
extern void fx_addFollowObject(Task *, short, short);
extern char g_35eba8[];

/* FUN_0015aea0 0x15AEA0, 224 bytes */
Task *FUN_0015aea0(int c, Task *o, short *p)
{
    S15AEA0 *s;
    Task *r;
    short x;
    short y;
    x = p[0];
    y = p[4];
    s = (S15AEA0 *)o->work;
    r = fx_createEffectTask(o, 0, fx_scriptTask, x, y, s);
    if (r) {
        S15AEA0 *t = (S15AEA0 *)r->work;
        unsigned d;
        actor_requestSpriteAnim(0x101, &t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x1000;
        t->dc = d;
        t->f5e8 = g_35eba8;
        t->f0f2 = 0xffff;
        t->f5e0 = 0;
        t->b8 = 9;
        t->f4 = gfx_nextObjDepth(t->dc, t->b8);
        fx_addFollowObject(r, x, y);
        return r;
    }
    return 0;
}
