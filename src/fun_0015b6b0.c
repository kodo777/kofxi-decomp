#include "symbols.h"

typedef struct S15B6B0 {
    char pad0[4];
    float f4;               /* 0x4 */
    unsigned char b8;       /* 0x8 */
    char pad9[0xdc - 9];
    unsigned dc;            /* 0xDC */
    char pade0[0xf2 - 0xe0];
    unsigned short f2;      /* 0xF2 */
    char padf4[0x268 - 0xf4];
    char f268[0x5e0 - 0x268];
    short f5e0;             /* 0x5E0 */
    char pad5e2[6];
    void *f5e8;             /* 0x5E8 */
} S15B6B0;

extern Task *fx_createEffectTask(Task *, int, void *, short, short, S15B6B0 *);
extern void actor_requestSpriteAnim(int, void *);
extern void fx_addFollowObject(Task *, short, short);
extern char g_35ebd8[];

/* FUN_0015b6b0 0x15B6B0, 240 bytes */
Task *FUN_0015b6b0(int a0, Task *o, short *q)
{
    Task *r;
    S15B6B0 *s = ((S15B6B0 *)o->work);
    short x;
    short y;
    x = q[0];
    y = q[4];
    r = fx_createEffectTask(o, 0, fx_scriptTask, x, y, s);
    if (r) {
        S15B6B0 *t = ((S15B6B0 *)r->work);
        unsigned d;
        actor_requestSpriteAnim((unsigned short)((a0 & 0xff) + 0x92), t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x1000;
        t->dc = d;
        t->f5e8 = g_35ebd8;
        t->f2 = 0xffff;
        t->f5e0 = 0;
        t->b8 = 9;
        t->f4 = gfx_nextObjDepth(t->dc, t->b8);
        fx_addFollowObject(r, x, y);
        return r;
    }
    return 0;
}
