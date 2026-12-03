#include "symbols.h"

typedef struct S159c50 {
    short x;
    short y;
    char pad0[0x8c - 4];
    unsigned char f8c;
    char pad1[0xdc - 0x8d];
    unsigned dc;
    char pad2[0xf2 - 0xe0];
    unsigned short f2;
    char pad3[0x268 - 0xf4];
    int f268;
    char pad4[0x298 - 0x26c];
    unsigned char f298;
    char pad5[0x5e0 - 0x299];
    short f5e0;
    char pad6[0x5e8 - 0x5e2];
    void *f5e8;
} S159c50;
typedef struct O159c50 { char pad[0x10]; S159c50 *p; } O159c50;
typedef struct A159c50 { short a; char pad[6]; short b; } A159c50;

extern char g_35e9a8[];
extern int fx_applyFacingOffset(S159c50 *, short *, short *);
extern O159c50 *fx_createEffectTask(O159c50 *, int, void *, int, int, int);
extern int actor_requestSpriteAnim(unsigned char, int *);
extern void fx_addFollowObject(O159c50 *, int, int);

/* FUN_00159c50 0x159C50, 352 bytes */
O159c50 *FUN_00159c50(int a0, O159c50 *o, A159c50 *a)
{
    S159c50 *s = o->p;
    O159c50 *r;
    int sx = a->a;
    int sy;
    short x = sx;
    short y;
    sy = a->b;
    y = sy;
    if (!fx_applyFacingOffset(s, &x, &y))
        return 0;
    r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
    if (r) {
        S159c50 *t = r->p;
        int c = a0 & 0xff;
        unsigned char v;
        unsigned d;
        if (c < 0x52) {
            v = (c - 4) & 0xff;
        } else {
            t->f298 = t->f298 + 3;
            v = (c - 0x29) & 0xff;
        }
        actor_requestSpriteAnim(v & 0xff, &t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        t->dc = d | 0x10000;
        t->f5e8 = g_35e9a8;
        t->f8c = t->f8c & 0xfd;
        t->f8c = t->f8c | (unsigned char)(s->f8c & 2);
        t->x = x;
        t->y = y;
        t->f2 = 0xffff;
        t->f5e0 = 0;
    }
    fx_addFollowObject(r, sx, sy);
    return r;
}
