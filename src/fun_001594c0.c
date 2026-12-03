#include "symbols.h"

typedef struct S1594c0 {
    short x;
    short y;
    float f4;
    unsigned char f8;
    char pad0[0x8c - 9];
    unsigned char f8c;
    char pad1[0xdc - 0x8d];
    unsigned dc;
    char pad2[0xf2 - 0xe0];
    unsigned short f2;
    char pad3[0x268 - 0xf4];
    int f268;
    char pad4[0x59c - 0x26c];
    unsigned char f59c;
    char pad5[0x5e0 - 0x59d];
    short f5e0;
    char pad6[0x5e8 - 0x5e2];
    void *f5e8;
} S1594c0;
typedef struct O1594c0 { char pad[0x10]; S1594c0 *p; } O1594c0;
typedef struct A1594c0 { short a; char pad[6]; short b; } A1594c0;

extern char g_35e988[];
extern int fx_applyFacingOffset(S1594c0 *, short *, short *);
extern O1594c0 *fx_createEffectTask(O1594c0 *, int, void *, int, int, int);
extern int actor_requestSpriteAnim(unsigned char, int *);
extern void fx_addFollowObject(O1594c0 *, int, int);
extern void FUN_0014e3f0(int, S1594c0 *);
extern void fx_deleteTask(O1594c0 *);

/* fx_createFollowAnimEffect 0x1594C0, 720 bytes */
/* desc: Spawns one or two follow effect objects with sprite anims 22 to 24 at a facing-adjusted offset from the owner. */
O1594c0 *fx_createFollowAnimEffect(int k, O1594c0 *o, A1594c0 *a)
{
    O1594c0 *r;
    O1594c0 *r2 = 0;
    unsigned char v;
    S1594c0 *s = o->p;
    S1594c0 *t;
    int sx = a->a;
    int sy;
    short x = sx;
    short y;
    unsigned d;
    sy = a->b;
    y = sy;
    if (!fx_applyFacingOffset(s, &x, &y))
        return 0;
    r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
    if (r) {
        t = r->p;
        d = s->dc & 0x3f;
        t->dc = d;
        t->dc = d | 0x10000;
        t->f5e8 = g_35e988;
        t->f8c = t->f8c & 0xfd;
        t->f8c = t->f8c | (unsigned char)(s->f8c & 2);
        switch ((unsigned char)k) {
        case 28:
            if (!(s->f59c & 4)) FUN_0014e3f0(0x508, s);
        case 27:
            v = 22;
            break;
        case 30:
            if (!(s->f59c & 4)) FUN_0014e3f0(0x508, s);
        case 29:
            v = 23;
            break;
        default:
            break;
        }
    }
    actor_requestSpriteAnim(v & 0xff, &t->f268);
    t->x = x;
    t->y = y;
    t->f8 = 10;
    t->f4 = gfx_nextObjDepth(t->dc, t->f8);
    t->f2 = 0xffff;
    t->f5e0 = 0;
    if ((unsigned char)k >= 29) {
        r2 = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
        if (r2) {
            t = r2->p;
            actor_requestSpriteAnim(24, &t->f268);
            d = s->dc & 0x3f;
            t->dc = d;
            t->dc = d | 0x10000;
            t->f5e8 = g_35e988;
            t->f8c = t->f8c & 0xfd;
            t->f8c = t->f8c | (unsigned char)(s->f8c & 2);
            t->x = x;
            t->y = y;
            t->f8 = 9;
            t->f4 = gfx_nextObjDepth(t->dc, t->f8);
            t->f2 = 0xffff;
            t->f5e0 = 0;
        } else {
            fx_deleteTask(r);
            r = 0;
        }
    }
    fx_addFollowObject(r, sx, sy);
    fx_addFollowObject(r2, sx, sy);
    return r;
}
