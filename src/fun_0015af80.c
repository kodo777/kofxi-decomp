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
} S15AF80;

extern Task *fx_createEffectTask(Task *, int, void *, short, short, S15AF80 *);
extern void actor_requestSpriteAnim(int, int *);
extern void fx_addFollowObject(Task *, short, short);
extern char D_35EBB0[];

/* FUN_0015af80 0x15AF80, 220 bytes */
Task *FUN_0015af80(int c, Task *o, short *p)
{
    Task *r;
    S15AF80 *s = ((S15AF80 *)o->work);
    short x;
    short y;
    x = p[0];
    y = p[4];
    r = fx_createEffectTask(o, 0, fx_scriptTask, x, y, s);
    if (r) {
        S15AF80 *t = (S15AF80 *)r->work;
        unsigned d;
        actor_requestSpriteAnim(0x100, &t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x1000;
        t->dc = d;
        t->f5e8 = D_35EBB0;
        t->f0f2 = 0xffff;
        t->f5e0 = 0;
        t->b8 = 9;
        t->f4 = gfx_nextObjDepth(t->dc, t->b8);
        fx_addFollowObject(r, x, y);
        return r;
    }
    return 0;
}
