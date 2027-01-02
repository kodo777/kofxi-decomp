#include "symbols.h"

typedef struct S15BC30 {
    char pad0[4];
    float f4;               /* 0x4 */
    unsigned char b8;       /* 0x8 */
    char pad9[0xdc - 9];
    unsigned dc;            /* 0xDC */
    char pade0[0xf2 - 0xe0];
    unsigned short f2;      /* 0xF2 */
    char padf4[0xf7 - 0xf4];
    unsigned char f7;       /* 0xF7 */
    char padf8[0x268 - 0xf8];
    char f268[0x5e0 - 0x268];
    short f5e0;             /* 0x5E0 */
    char pad5e2[6];
    void *f5e8;             /* 0x5E8 */
} S15BC30;

extern Task *fx_createEffectTask(Task *, int, void *, short, short, void *);
extern void actor_requestSpriteAnim(int, void *);
extern void fx_addFollowObject(char *, short, short);
extern char g_35ec08[];

/* FUN_0015bc30 0x15BC30, 224 bytes */
Task *FUN_0015bc30(int a0, Task *o, short *q)
{
    Task *r;
    S15BC30 *s = ((S15BC30 *)o->work);
    short x;
    short y;
    s->f7 = 0;
    x = q[0];
    y = q[4];
    r = fx_createEffectTask(o, 0, fx_scriptTask, x, y, s);
    if (r) {
        S15BC30 *t = ((S15BC30 *)r->work);
        unsigned d;
        actor_requestSpriteAnim(0xCD, t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x1000;
        t->dc = d;
        t->f5e8 = g_35ec08;
        t->f2 = 0xffff;
        t->f5e0 = 0;
        t->b8 = 9;
        t->f4 = gfx_nextObjDepth(t->dc, t->b8);
        fx_addFollowObject((char *)r, x, y);
        return r;
    }
    return 0;
}
