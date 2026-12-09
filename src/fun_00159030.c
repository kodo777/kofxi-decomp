#include "symbols.h"

typedef struct S159030 { char pad[0x8c]; unsigned char f8c; char pad1[0xdc - 0x8d]; unsigned dc; char pad2[0xf2 - 0xe0]; unsigned short f2; char pad3[0x268 - 0xf4]; char f268[0x5e0 - 0x268]; short f5e0; char pad5[6]; void *f5e8; } S159030;

extern int fx_applyFacingOffset(S159030 *, short *, short *);
extern Task *fx_createEffectTask(Task *, int, void *, int, int, int);
extern void actor_requestSpriteAnim(unsigned short, void *);
extern void FUN_0014e3f0(int, int);
extern void fx_addFollowObject(Task *, short, short);
extern char g_35e970[];

/* fx_cmdSpawnFollowAnimByCmd 0x159030, 352 bytes */
/* desc: Spawns a follow script effect at a facing-adjusted offset with animation command-2 and a matching sound unless the owner
 * is muted. */
Task *fx_cmdSpawnFollowAnimByCmd(int a0, Task *o, short *q)
{
    Task *r;
    S159030 *s = ((S159030 *)o->work);
    short x = q[0];
    short px = x;
    short y = q[4];
    short py = y;
    if (!fx_applyFacingOffset(s, &px, &py)) return 0;
    r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
    if (r) {
        unsigned char k = a0;
        S159030 *t = ((S159030 *)r->work);
        unsigned d;
        actor_requestSpriteAnim(k - 2, t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x10000;
        t->dc = d;
        t->f5e8 = g_35e970;
        t->f8c &= 0xfd;
        t->f8c |= s->f8c & 2;
        if (!(*((unsigned char *)s + 0x59c) & 4)) FUN_0014e3f0((k + 11) | 0x100, 0);
        *(short *)t = px;
        *(short *)((char *)t + 2) = py;
        t->f2 = 0xffff;
        t->f5e0 = 0;
    }
    fx_addFollowObject(r, x, y);
    return r;
}
