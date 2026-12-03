#include "symbols.h"

typedef struct S159930 { short f0; short f2; char pad[0x88]; unsigned char f8c; char pad1[0x4f]; unsigned dc; char pad2[0x12]; unsigned short ff2; char pad3[0x4ec]; short f5e0; char pad4[6]; void *f5e8; } S159930;
typedef struct O159930 { char pad[0x10]; S159930 *p; } O159930;
typedef struct A159930 { short a; char pad[6]; short b; } A159930;

extern char D_35E998[];
extern int fx_applyFacingOffset(S159930 *, short *, short *);
extern O159930 *fx_createEffectTask(O159930 *, int, void *, int, int, int);
extern void actor_requestSpriteAnim(int, void *);
extern void fx_addFollowObject(O159930 *, short, short);

/* FUN_00159930 0x159930, 320 bytes */
O159930 *FUN_00159930(int a0, O159930 *o, A159930 *a)
{
    S159930 *s = o->p;
    O159930 *r;
    short x, y, sx, sy;
    sx = a->a;
    sy = a->b;
    y = sy;
    x = sx;
    if (!fx_applyFacingOffset(s, &sx, &sy)) return 0;
    r = fx_createEffectTask(o,0, fx_scriptTask, 0, 0, 0);
    if (r) {
        unsigned d;
        o = (O159930 *)r->p;
#define t ((S159930 *)o)
        actor_requestSpriteAnim((unsigned char)(((unsigned char)a0) - 7), (char *)t + 0x268);
        d = s->dc & 0x3f;
        t->dc = d;
        t->dc = d | 0x10000;
        t->f5e8 = D_35E998;
        t->f8c &= 0xfd;
        t->f8c |= s->f8c & 2;
        t->f0 = sx;
        t->f2 = sy;
        t->ff2 = 0xffff;
        t->f5e0 = 0;
#undef t
    }
    fx_addFollowObject(r, x, y);
    return r;
}
