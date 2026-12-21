#include "symbols.h"

typedef struct Obj {
    short x0;
    short x2;
    char pad4[0x8 - 4];
    short x8;
    char pad0a[0x10 - 0xa];
    struct Obj *p10;
    char pad14[0x8c - 0x14];
    unsigned char f8c;
    char pad8d[0xdc - 0x8d];
    int fdc;
    char padE0[0xf2 - 0xe0];
    unsigned short fF2;
    char padF4[0x319 - 0xf4];
    unsigned char f319;
    char pad31a[9];
    unsigned char f323;
    char pad324[9];
    unsigned char f32d;
    char pad32e[9];
    unsigned char f337;
    char pad338[0x5e0 - 0x338];
    short f5e0;
    char pad5e2[0x5e8 - 0x5e2];
    void *f5e8;
} Obj;

extern int fx_applyFacingOffset(Obj *o, short *a, short *b);
extern Obj *fx_createEffectTask(Obj *o, int a, void *fn, int b, int c, int d);
extern void actor_requestSpriteAnim(int a, void *p);
extern void fx_addFollowObject(Obj *o, int a, int b);
extern char g_35ea18[];

/* FUN_0015a970 0x15A970, 416 bytes */
Obj *FUN_0015a970(int arg0, Obj *arg1, Obj *arg2)
{
    Obj *r;
    int x;
    int y;
    short sa, sb;
    Obj *s;
    Obj *o;

    o = arg1;
    s = o->p10;
    if (!s)
        return 0;
    x = arg2->x0;
    sa = x;
    y = arg2->x8;
    sb = y;
    if (!fx_applyFacingOffset(s, &sa, &sb))
        return 0;
    r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
    if (r) {
        o = r->p10;
        actor_requestSpriteAnim((unsigned char)(((arg0 & 0xff) - 75) * 2 + 70), (char *)o + 0x268);
        {
            int d = s->fdc & 0x3f;
            o->fdc = d;
            o->fdc = d | 0x10000;
        }
        o->f5e8 = g_35ea18;
        o->f8c &= 0xfd;
        o->f8c |= s->f8c & 2;
        o->x0 = sa;
        o->x2 = sb;
        o->fF2 = 0xffff;
        o->f5e0 = 0;
    }
    fx_addFollowObject(r, x, y);
    return r;
}

/* fx_opSetOwnerFlags80 0x15AAC0 */
int fx_opSetOwnerFlags80(int a0, Obj *a1)
{
    if (a1) {
        Obj *p = a1->p10;
        p->f319 |= 0x80;
        p->f323 |= 0x80;
        p->f32d |= 0x80;
        p->f337 |= 0x80;
    }
    return 0;
}
