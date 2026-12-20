/* NON-MATCHING best attempt: seed from the 2026-12-21 library-label audit pilot (relabelled game): pilot 94.5% positional, 96.4% aligned over 0x15AF80-0x15B060 (0x15AFAC is a false start, one function): scheduling of the fx_scriptTask lo. */
#include "symbols.h"

typedef struct S {
    char pad0[4];
    float f4;
    unsigned char f8;
    char pad1[0xdc - 9];
    unsigned dc;
    char pad2[0xf2 - 0xe0];
    unsigned short ff2;
    char pad3[0x5e0 - 0xf4];
    short f5e0;
    char pad4[0x5e8 - 0x5e2];
    void *f5e8;
} S;
typedef struct A { short a; char pad[6]; short b; } A;

extern char g_35ebb0[];
extern Task *fx_createEffectTask(Task *, int, void *, int, int, int);
extern void actor_requestSpriteAnim(int, void *);
extern void fx_addFollowObject(Task *, int, int);

Task *FUN_0015af80(int a0, Task *o, A *a)
{
    Task *r;
    S *t;
    int x = a->a;
    int y = a->b;
    S *s = (S *)o->work;
    unsigned d;
    r = fx_createEffectTask(o, 0, fx_scriptTask, x, y, (int)s);
    if (r) {
    t = (S *)r->work;
    actor_requestSpriteAnim(0x100, (char *)t + 0x268);
    d = s->dc & 0x3f;
    t->dc = d;
    t->dc = d | 0x1000;
    t->f5e8 = g_35ebb0;
    t->ff2 = 0xffff;
    t->f5e0 = 0;
    t->f8 = 9;
    t->f4 = gfx_nextObjDepth(t->dc, t->f8);
    fx_addFollowObject(r, x, y);
    return r;
    }
    return 0;
}
