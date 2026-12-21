#include "symbols.h"

typedef struct Obj {
    short x0;
    short x2;
    char pad4[0x8 - 4];
    short x8;
    char pad0a[0x10 - 0xa];
    struct Obj *p10;
    char pad14[0xdc - 0x14];
    unsigned int fdc;
    char padE0[0xf2 - 0xe0];
    unsigned short fF2;
    char padF4[0x5e0 - 0xf4];
    short f5e0;
    char pad5e2[0x5e8 - 0x5e2];
    void *f5e8;
} Obj;

extern int fx_applyFacingOffset(Obj *o, short *a, short *b);
extern Obj *fx_createEffectTask(Obj *o, int a, void *fn, int b, int c, int d);
extern void actor_requestSpriteAnim(int a, void *p);
extern void fx_addFollowObject(Obj *o, int a, int b);
extern char g_35ea08[];

/* FUN_0015a6f0 0x15A6F0, 432 bytes */
Obj *FUN_0015a6f0(int arg0, Obj *arg1, Obj *arg2)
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
        int v = ((arg0 & 0xff) - 4) & 0xff;
        o = r->p10;
        if (s->fdc & 0x200)
            v = (v + 2) & 0xff;
        else if ((s->fdc & 0xc) >> 2)
            v = (v + 1) & 0xff;
        actor_requestSpriteAnim((unsigned char)v, (char *)o + 0x268);
        {
            int d = s->fdc & 0x3f;
            o->fdc = d;
            o->fdc = d | 0x10000;
        }
        o->f5e8 = g_35ea08;
        o->x0 = sa;
        o->x2 = sb;
        o->fF2 = 0xffff;
        o->f5e0 = 0;
    }
    fx_addFollowObject(r, x, y);
    return r;
}

/* func_0015A850 0x15A850 */
int func_0015A850(int a0, Obj *a1)
{
    g_sides[(a1->p10->fdc & 0xc) >> 2].b07++;
    return 0;
}
