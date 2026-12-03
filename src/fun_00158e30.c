#include "symbols.h"

typedef struct S158e30 {
    short f0;
    short f2;
    char pad0[0x8c - 4];
    unsigned char f8c;
    char pad1[0xdc - 0x8d];
    unsigned dc;
    char pad2[0xf2 - 0xe0];
    unsigned short ff2;
    char pad3[0x5e0 - 0xf4];
    short f5e0;
    char pad4[0x5e8 - 0x5e2];
    void *f5e8;
} S158e30;
typedef struct O158e30 { char pad[0x10]; S158e30 *p; } O158e30;
typedef struct A158e30 { short a; char pad[6]; short b; } A158e30;

extern char g_35e968[];
extern int fx_applyFacingOffset(S158e30 *, short *, short *);
extern O158e30 *fx_createEffectTask(O158e30 *, int, void *, int, int, int);
extern void actor_requestSpriteAnim(int, void *);
extern void fx_addFollowObject(O158e30 *, int, int);

/* fx_cmdSpawnFollowAnim10 0x158E30 */
/* desc: Spawns a script effect with animation 10 at a facing-adjusted offset and registers it as a follow object. */
O158e30 *fx_cmdSpawnFollowAnim10(int a0, O158e30 *o, A158e30 *a)
{
    O158e30 *r;
    S158e30 *s = o->p;
    int a1 = a->a;
    int a2;
    short x = a1;
    short y;
    /* the parameter o is reused for the child's work struct (o = r->p) */
#define t ((S158e30 *)o)
    y = a2 = a->b;
    if (!fx_applyFacingOffset(s, &x, &y))
        return 0;
    r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
    if (r) {
        unsigned d;
        o = (O158e30 *)r->p;
        actor_requestSpriteAnim(10, (char *)t + 0x268);
        d = s->dc & 0x3f;
        t->dc = d;
        t->dc = d | 0x10000;
        t->f5e8 = g_35e968;
        t->f8c &= 0xfd;
        t->f8c |= s->f8c & 2;
        t->f0 = x;
        t->f2 = y;
        t->ff2 = 0xffff;
        t->f5e0 = 0;
    }
    fx_addFollowObject(r, a1, a2);
    return r;
#undef t
}

typedef struct S158f60 {
    char pad[0x319];
    unsigned char f319;
    char pad1[9];
    unsigned char f323;
    char pad2[9];
    unsigned char f32d;
    char pad3[9];
    unsigned char f337;
} S158f60;
typedef struct O158f60 { char pad[0x10]; S158f60 *p; } O158f60;

/* fx_opSetOwnerFlags8 0x158F60 */
