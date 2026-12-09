#include "symbols.h"

typedef struct S159190 { char pad[0x8c]; unsigned char f8c; char pad1[0xdc - 0x8d]; unsigned dc; char pad2[0xf2 - 0xe0]; unsigned short f2; char pad3[0x268 - 0xf4]; char f268[0x5e0 - 0x268]; short f5e0; char pad5[6]; void *f5e8; } S159190;

extern int fx_applyFacingOffset(S159190 *, short *, short *);
extern Task *fx_createEffectTask(Task *, int, void *, int, int, int);
extern void actor_requestSpriteAnim(unsigned short, void *);
extern void FUN_0014e3f0(int, int);
extern void fx_addFollowObject(Task *, short, short);
extern char g_35e978[];

/* fx_cmdSpawnFollowAnim15to17 0x159190, 448 bytes */
/* desc: Spawns a follow script effect at a facing-adjusted offset with animation 15 to 17 chosen from the command number, playing
 * sound 0x11e or 0x11f. */
Task *fx_cmdSpawnFollowAnim15to17(int a0, Task *o, short *q)
{
    Task *r;
    S159190 *s = ((S159190 *)o->work);
    short x = q[0];
    short px = x;
    short y = q[4];
    short py = y;
    if (!fx_applyFacingOffset(s, &px, &py)) return 0;
    r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
    if (r) {
        unsigned char k = a0;
        S159190 *t = ((S159190 *)r->work);
        unsigned d;
        actor_requestSpriteAnim((k - 16) % 3 + 15, t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x10000;
        t->dc = d;
        t->f5e8 = g_35e978;
        t->f8c &= 0xfd;
        t->f8c |= s->f8c & 2;
        if (!(*((unsigned char *)s + 0x59c) & 4)) {
            switch (k) {
            case 19: FUN_0014e3f0(0x11e, 0); break;
            case 20: FUN_0014e3f0(0x11f, 0); break;
            case 21: FUN_0014e3f0(0x11f, 0); break;
            }
        }
        *(short *)t = px;
        *(short *)((char *)t + 2) = py;
        t->f2 = 0xffff;
        t->f5e0 = 0;
    }
    fx_addFollowObject(r, x, y);
    return r;
}
