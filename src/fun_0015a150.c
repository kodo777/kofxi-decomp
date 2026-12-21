#include "symbols.h"

typedef struct S15A150 {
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
} S15A150;

extern Task *fx_createEffectTask(Task *, int, void *, int, int, int);
extern int fx_applyFacingOffset(S15A150 *, short *, short *);
extern void actor_requestSpriteAnim(int, void *);
extern void fx_addFollowObject(Task *, int, int);
extern char g_35e9e0[];

Task *FUN_0015a150(int a0, Task *o, short *q)
{
    Task *r;
    S15A150 *s = ((S15A150 *)o->work);
    short x;
    short y;
    int x0 = q[0];
    int y0;
    x = x0;
    y0 = q[4];
    y = y0;
    if (!fx_applyFacingOffset(s, &x, &y))
        return 0;
    r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
    if (r) {
        S15A150 *t = ((S15A150 *)r->work);
        unsigned d;
        int n = a0 & 0xff;
        actor_requestSpriteAnim((unsigned short)((n - 0x38) * 2 + 0x3f), t->f268);
        t->f5e8 = g_35e9e0;
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x10000;
        t->dc = d;
        t->b8c &= 0xfd;
        t->b8c |= (s->b8c & 2);
        t->ff2 = 0xffff;
        t->f5e0 = 0;
        t->f0 = x;
        t->f2 = y;
        t->b8 = 9;
        t->f4 = gfx_nextObjDepth(t->dc, t->b8);
        fx_addFollowObject(r, x0, y0);
        return r;
    }
    return 0;
}
