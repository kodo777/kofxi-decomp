/* NON-MATCHING best attempt: best 92.7%: registers and size match; only first-call arg setup order differs (ours 'addiu a2,%lo(fx_scriptTask)' before 'move a1,zero; move t1,s4', target puts the addiu in the jal delay slot; scheduler tie on source order), same pattern as 0x15adc0/0x15aea0/0x15af80. Declaring locals S*s, Task*r, x, y before assigning fixed the s1-s3 colouring (91.6->92.7%); 'if(r){...return r;} return 0' beats early return (86.0%); passing o->work directly as arg 6: no change. Saved attempt needs D_35EBE0 (calib/symbols.tsv). */
#include "symbols.h"

typedef struct S15B7A0 {
    char pad0[4];
    float f4;
    unsigned char f8;
    char pad9[0xd3];
    unsigned dc;
    char pad1[0x12];
    unsigned short ff2;
    char pad2[0x4ec];
    short f5e0;
    char pad3[6];
    void *f5e8;
} S15B7A0;

extern char D_35EBE0[];
extern Task *fx_createEffectTask(Task *, int, void *, short, short, void *);
extern void actor_requestSpriteAnim(int, void *);
extern void fx_addFollowObject(Task *, short, short);

/* FUN_0015b7a0 0x15B7A0, 224 bytes */
Task *FUN_0015b7a0(int a0, Task *o, short *q)
{
    S15B7A0 *s;
    Task *r;
    short x, y;
    x = q[0];
    y = q[4];
    s = (S15B7A0 *)o->work;
    r =fx_createEffectTask(o, 0, fx_scriptTask, x, y, o->work);
    if (r) {
        S15B7A0 *t = (S15B7A0 *)r->work;
        unsigned d;
        actor_requestSpriteAnim(0xd0, (char *)t + 0x268);
        d = s->dc & 0x3f;
        t->dc = d;
        t->dc = d | 0x1000;
        t->f5e8 = D_35EBE0;
        t->ff2 = 0xffff;
        t->f5e0 = 0;
        t->f8 = 9;
        t->f4 = gfx_nextObjDepth(t->dc, t->f8);
        fx_addFollowObject(r, x, y);
        return r;
    }
    return 0;
}
