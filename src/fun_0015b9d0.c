#include "symbols.h"
#include "camera.h"

typedef struct S15B9D0 {
    short x;
    short y;
    float f4;               /* 0x4 */
    unsigned char b8;       /* 0x8 */
    char pad9[0x8c - 9];
    unsigned char b8c;      /* 0x8C */
    char pad8d[0xdc - 0x8d];
    unsigned dc;            /* 0xDC */
    char pade0[0xf2 - 0xe0];
    unsigned short f2;      /* 0xF2 */
    char padf4[0x268 - 0xf4];
    char f268[0x5e0 - 0x268];
    short f5e0;             /* 0x5E0 */
    char pad5e2[6];
    void *f5e8;             /* 0x5E8 */
    short f5ec;             /* 0x5EC */
    short f5ee;             /* 0x5EE */
} S15B9D0;


extern Task *fx_createEffectTask(Task *, int, void *, short, short, S15B9D0 *);
extern void actor_requestSpriteAnim(int, void *);
extern char g_35ebf8[];

/* FUN_0015b9d0 0x15B9D0, 336 bytes */
Task *FUN_0015b9d0(int a0, Task *o)
{
    Task *r;
    S15B9D0 *s = ((S15B9D0 *)o->work);
    short x = g_cam.scrollX + 320;
    short y = g_cam.scrollY.v + 424;
    r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, s);
    if (r) {
        S15B9D0 *t = ((S15B9D0 *)r->work);
        unsigned d;
        actor_requestSpriteAnim(0xAA, t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x1000;
        t->dc = d;
        t->f5e8 = g_35ebf8;
        t->x = x;
        t->y = y;
        if (t->b8c & 2)
            t->f5ec = 310;
        else
            t->f5ec = 330;
        t->f5ee = 424;
        t->f2 = 0xffff;
        t->f5e0 = 0;
        t->b8 = 10;
        t->f4 = gfx_nextObjDepth(t->dc, t->b8);
    }
    g_sideWork[(s->dc & 0xc) >> 2].i08 = (int)r;
    return r;
}
