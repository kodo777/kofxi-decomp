#include "symbols.h"

typedef struct S159930 { short f0; short f2; char pad[0x88]; unsigned char f8c; char pad1[0x4f]; unsigned dc; char pad2[0x12]; unsigned short ff2; char pad3[0x4ec]; short f5e0; char pad4[6]; void *f5e8; } S159930;
typedef struct A159930 { short a; char pad[6]; short b; } A159930;

extern char D_35E998[];
extern int fx_applyFacingOffset(S159930 *, short *, short *);
extern Task *fx_createEffectTask(Task *, int, void *, int, int, int);
extern void actor_requestSpriteAnim(int, void *);
extern void fx_addFollowObject(Task *, short, short);

/* fx_cmdSpawnFollowAnim32to33 0x159930, 320 bytes */
/* desc: Effect command handler for commands 39 and 40 (table at 0x35ea20) that spawns a follow script effect at a facing-adjusted
 * offset with sprite animation command-7 (32 or 33). */
Task *fx_cmdSpawnFollowAnim32to33(int a0, Task *o, A159930 *a)
{
    S159930 *s = ((S159930 *)o->work);
    Task *r;
    short x, y, sx, sy;
    sx = a->a;
    sy = a->b;
    y = sy;
    x = sx;
    if (!fx_applyFacingOffset(s, &sx, &sy)) return 0;
    r = fx_createEffectTask(o,0, fx_scriptTask, 0, 0, 0);
    if (r) {
        unsigned d;
        o = (Task *)((S159930 *)r->work);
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
