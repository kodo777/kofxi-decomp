/* NON-MATCHING best attempt: best 99.9%: 2026-12-15 lead: per-branch user float temp in braces { fw = w1; x = obj->x + fw * obj->scale; } else { fw = w1; x = obj->x - fw*scale; } (same for fh/h1, float fw, fh declared first) FIXES all 8 FPU cvt/lwc1 register diffs (user var numbered before the load), but drops the re-sext of x after the join (dsll32/dsra32 v1 at 0x146798) and puts y in s0 instead of a0 (98.7%); next: keep the braced temps and recover the extra sext (e.g. x as int temp then short, or a short tmp assigned in each branch). Hoisting fw=w1 before the if hoists the cvt (94.4%); (fw = w1) inside the expression is propagated away (99.9%, regs unchanged); w1*scale+obj->x only swaps madd args; short w1/h1 == (short) int (99.9%). Separate GPR diff at the v[] block (t2/t1/t0 vs a6/a5/a4) disappears under explain's residue replay, so it is likely stack residue/layout, not C */
#include "symbols.h"

extern int actor_getOwnerActor(int);
extern void actor_requestScriptJump(char *obj, unsigned short a);
extern void FUN_003046e0(float a, int col, int z, float *v, int n, float b);
extern float math_fabsf(float x);

/* FUN_00146500 0x146500, 1616 bytes */
int FUN_00146500(unsigned short *p, char *obj)
{
    float fw, fh;
    char *t;
    short hit = 0;
    unsigned short a = p[0];
    short w1 = p[1] * *(float *)(obj + 0x90);
    short h1 = p[2] * *(float *)(obj + 0x90);
    short w2 = p[3] * *(float *)(obj + 0x90);
    short h2 = p[4] * *(float *)(obj + 0x94);
    short flag = *(short *)(p + 5);
    short qw;
    short qh;
    short x, y;
    short dx;
    short dy;
    t =(char *)actor_getOwnerActor((int)obj);
    qw = *(unsigned char *)(t + 0x357) * *(float *)(t + 0x90);
    qh = *(unsigned char *)(t + 0x358) * *(float *)(t + 0x94);
    if (*(unsigned char *)(obj + 0x8c) & 2)
        x = *(short *)obj + (fw = w1) * *(float *)(obj + 0x90);
    else
        x = *(short *)obj - (fw = w1) * *(float *)(obj + 0x90);
    if (*(unsigned char *)(obj + 0x8c) & 1)
        y = *(short *)(obj + 2) + (fh = h1) * *(float *)(obj + 0x94);
    else
        y = *(short *)(obj + 2) - (fh = h1) * *(float *)(obj + 0x94);
    {
        short tx, ty;
        if (*(unsigned char *)(t + 0x8c) & 2)
            tx = *(short *)t + *(short *)(t + 0x350) * *(float *)(t + 0x90);
        else
            tx = *(short *)t - *(short *)(t + 0x350) * *(float *)(t + 0x90);
        if (*(unsigned char *)(t + 0x8c) & 1)
            ty = *(short *)(t + 2) + *(short *)(t + 0x352) * *(float *)(t + 0x94);
        else
            ty = *(short *)(t + 2) - *(short *)(t + 0x352) * *(float *)(t + 0x94);
        dx = math_fabsf(tx - x);
        dy = math_fabsf(ty - y);
        if (dx <= qw + w2 && dy <= qh + h2)
            hit = 1;
    }
    if (flag == 0 && hit == 1) {
        actor_requestScriptJump(obj, a);
    } else if (flag == 1 && hit == 0) {
        actor_requestScriptJump(obj, a);
    }
    if (g_9ba208 & 0x800) {
        float v[10];
        v[0] = x - w2;
        v[2] = x - w2;
        v[8] = x - w2;
        v[4] = x + w2;
        v[6] = x + w2;
        v[1] = y - h2;
        v[7] = y - h2;
        v[9] = y - h2;
        v[3] = y + h2;
        v[5] = y + h2;
        FUN_003046e0(1.0f, 0xffff00, 0, v, 5, *(float *)(obj + 4));
    }
    return 6;
}
