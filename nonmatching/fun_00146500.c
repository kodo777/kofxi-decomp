/* NON-MATCHING best attempt: best 99.9%: only FPU reg choice in obj-side madd/msub (target cvt(w1) f5, f90 load f4; ours swapped). Retry tried: w1*f90+x order, comma temp for f90, (fw=w1) assignment temp both sides, int w1=(short)(...). Parked retry 2026-11-26 also tried: f90*w1+x order (no change), static inline addmul(w,s,b) forcing arg order (madd operands swap, regs don't), opt_common_subs off (breaks t90 CSE, much worse), ternary x=(c)?a:b (97.5%, drops per-branch trunc), float *sc=obj+0x90 local (kept in GPR, worse), opt_dead_assignments off (no change). cvt(w1) always gets f4 regardless of operand order */
#include "symbols.h"

extern int actor_getOwnerActor(int);
extern void actor_requestScriptJump(char *obj, unsigned short a);
extern void FUN_003046e0(float a, int col, int z, float *v, int n, float b);
extern float math_fabsf(float x);

/* FUN_00146500 0x146500, 1616 bytes */
int FUN_00146500(unsigned short *p, char *obj)
{
    char *t;
    short hit = 0;
    unsigned short a = p[0];
    int w1 = (short)(p[1] * *(float *)(obj + 0x90));
    int h1 = (short)(p[2] * *(float *)(obj + 0x90));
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
        x = *(short *)obj + *(float *)(obj + 0x90) * w1;
    else
        x = *(short *)obj - *(float *)(obj + 0x90) * w1;
    if (*(unsigned char *)(obj + 0x8c) & 1)
        y = *(short *)(obj + 2) + *(float *)(obj + 0x94) * h1;
    else
        y = *(short *)(obj + 2) - *(float *)(obj + 0x94) * h1;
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
