/* NON-MATCHING best attempt: best 92.7%: registers and size match; only first-call arg setup order differs (ours 'addiu a2,%lo(fx_scriptTask)' before 'move a1,zero', target has it in the jal delay slot; explain: scheduler tie goes to source order). Tried local order x/y/s (decl S*s, Task*r, x, y fixed colouring), if(r){...return r;} return 0 (not early return), arg prototype types uchar/short/int and (int)fx_scriptTask cast: no change. Not tried: a different source form for the 0 second arg or the function-pointer arg. */
#include "symbols.h"

typedef struct S15ADC0 { char pad0[4]; float f4; unsigned char f8; char pad1[0xdc - 9]; unsigned dc; char pad2[0xf2 - 0xe0]; unsigned short f2; char pad3[0x268 - 0xf4]; char f268[0x5e0 - 0x268]; short f5e0; char pad5[6]; void *f5e8; } S15ADC0;

extern Task *fx_createEffectTask(Task *, int, void *, int, int, void *);
extern void actor_requestSpriteAnim(int, void *);
extern void fx_addFollowObject(Task *, short, short);
extern char g_35eba0[];

/* FUN_0015adc0 0x15ADC0, 224 bytes */
Task *FUN_0015adc0(int a0, Task *o, short *q)
{
    S15ADC0 *s;
    Task *r;
    short x = q[0];
    short y = q[4];
    s = ((S15ADC0 *)o->work);
    r = fx_createEffectTask(o, 0, fx_scriptTask, x, y, s);
    if (r) {
        S15ADC0 *t = ((S15ADC0 *)r->work);
        unsigned d;
        actor_requestSpriteAnim(240, t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x1000;
        t->dc = d;
        t->f5e8 = g_35eba0;
        t->f2 = 0xffff;
        t->f5e0 = 0;
        t->f8 = 9;
        t->f4 = gfx_nextObjDepth(t->dc, t->f8);
        fx_addFollowObject(r, x, y);
        return r;
    }
    return 0;
}
