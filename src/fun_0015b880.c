#include "symbols.h"

typedef struct S15b880 { char pad[0xdc]; unsigned dc; char pad2[0xf2 - 0xe0]; unsigned short f2; char pad3[0x268 - 0xf4]; char f268[0x5e0 - 0x268]; short f5e0; char pad5[6]; void *f5e8; } S15b880;

extern int fx_applyFacingOffset(S15b880 *, short *, short *);
extern Task *fx_createEffectTask(Task *, int, void *, short, short, S15b880 *);
extern void actor_requestSpriteAnim(unsigned short, void *);
extern void fx_addFollowObject(Task *, short, short);
extern char g_35ebe8[];
extern char g_35ebf0[];

/* FUN_0015b880 0x15B880, 336 bytes */
Task *FUN_0015b880(int a0, Task *o, short *q)
{
    Task *r;
    S15b880 *s = ((S15b880 *)o->work);
    short x = q[0];
    short px = x;
    short y = q[4];
    short py = y;
    if (!fx_applyFacingOffset(s, &px, &py)) return 0;
    r = fx_createEffectTask(o, 0, fx_scriptTask, x, y, s);
    if (r) {
        unsigned char k = a0;
        S15b880 *t = ((S15b880 *)r->work);
        unsigned d;
        actor_requestSpriteAnim(k + 0xca, t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x1000;
        t->dc = d;
        switch (k) {
        case 1: t->f5e8 = g_35ebf0; break;
        default:
        case 0:
        case 2: t->f5e8 = g_35ebe8; break;
        }
        *(short *)t = px;
        *(short *)((char *)t + 2) = py;
        t->f2 = 0xffff;
        t->f5e0 = 0;
    }
    fx_addFollowObject(r, x, y);
    return r;
}
