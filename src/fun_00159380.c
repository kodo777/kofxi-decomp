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
    char padF4[0x5e0 - 0xf4];
    short f5e0;
    char pad5e2[0x5e8 - 0x5e2];
    void *f5e8;
} Obj;

extern int fx_applyFacingOffset(Obj *o, short *a, short *b);
extern Obj *fx_createEffectTask(Obj *o, int a, void *fn, int b, int c, int d);
extern void actor_requestSpriteAnim(int a, void *p);
extern void fx_addFollowObject(Obj *o, int a, int b);
extern char D_35E980[];

/* fx_cmdSpawnFollowAnim19to20 0x159380, 320 bytes */
/* desc: Effect command handler for commands 25 and 26 (table at 0x35ea20) that spawns a follow script effect at a facing-adjusted
 * offset with sprite animation command-6 (19 or 20). */
Obj *fx_cmdSpawnFollowAnim19to20(int arg0, Obj *arg1, Obj *arg2)
{
    Obj *r;
    int x;
    int y;
    short sa, sb;
    Obj *s;
    Obj *o;

    o = arg1;
    s = o->p10;
    x = arg2->x0;
    sa = x;
    y = arg2->x8;
    sb = y;
    if (!fx_applyFacingOffset(s, &sa, &sb))
        return 0;
    r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
    if (r) {
        o = r->p10;
        actor_requestSpriteAnim((unsigned char)((arg0 & 0xff) - 6), (char *)o + 0x268);
        {
            int d = s->fdc & 0x3f;
            o->fdc = d;
            o->fdc = d | 0x10000;
        }
        o->f5e8 = D_35E980;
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
