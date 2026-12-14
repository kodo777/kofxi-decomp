/* NON-MATCHING best attempt: best 99.9% (1 word left): (g_1c09bf0 + s3)[idx] pointer-scaled form fixes the addu v0,s6,v0 swap. Left: target addu v1,v1(f4F9*0xC00),s1; ours always s1 first. Tried: s1+X, X+s1, 0xC00*f4F9, temp m = X+s1 (adds a 2nd swap), unsigned s1, ungrouped s1+X+tbl*16 (2nd swap), (s3+g) form, increment order (scheduler swap). Next: permuter on this one addu, or an s1 form other than an int induction var */
/* NON-MATCHING best attempt: best 99.9%: pragma opt_strength_reduction off (95.3->98.8), `s0 > f4FD` fixes slt at, (s1 + f4F9*0xC00) grouping fixes sll order, (g_1c09bf0 + s3)[idx] pointer-scaled form fixes addu v0,s6,v0. Left: one commutative addu swap (target addu v1,v1(f4F9*0xC00),s1; ours s1 first for s1+X, X+s1, temp m, unsigned s1, 0xC00*f4F9, ungrouped). t0/a4 diffs are the same register ($8), cosmetic. */
#include "symbols.h"
#include "menuctx.h"

extern unsigned char D_3998A0[]; /* 0x3998A0 */
extern unsigned short D_9BF240[]; /* 0x9BF240 */
extern unsigned short *g_1c09bf0; /* 0x1C09BF0 */
extern void FUN_00205390(int a, int b);
extern void FUN_00205210(void);

/* FUN_00205ea0 0x205EA0, 752 bytes */
#pragma push
#pragma opt_strength_reduction off
void FUN_00205ea0(unsigned char s5, unsigned char s4)
{
    unsigned long long c;
    int s3;
    int s2;
    int s1;
    int s0;
    int a2;
    int t0;
    int a3;
    unsigned long long flag;
    int o;
    if (g_menuCtx->fC != 0) s5 = 0;
    if (g_menuCtx->f8 != 0 && g_menuCtx->f1C == 0) {
        c = s4;
        t0 = 1;
        a3 = 1;
        if (g_menuCtx->f20 == g_menuCtx->f4FA) {
            if (D_3998A0[g_menuCtx->f0] == g_menuCtx->f4F9) a3 = 0;
        }
        if (a3 == 0 && g_menuCtx->f4FF == 0) t0 = 0;
        for (s3 = g_menuCtx->f4FB, flag = t0 != 0; s3 < g_menuCtx->f4FD + 1 && (s0 = s5) < 15; s5++, s3++) {
            o = s3 << 1;
            s4 = c;
            s1 = g_menuCtx->f4FC << 8;
            for (s2 = g_menuCtx->f4FC; s2 < g_menuCtx->f4FE + 1 && (a2 = s4) < g_menuCtx->f502; s4++, s1 += 256, s2++) {
                if (flag != 0 || s0 < g_menuCtx->f4FB || s0 > g_menuCtx->f4FD || a2 < g_menuCtx->f4FC || g_menuCtx->f4FE < a2) {
                    unsigned short v;
                    if (g_menuCtx->f4FF != 0) {
                        v = (g_1c09bf0 + s3)[g_menuCtx->tbl[g_menuCtx->f4F9 * 16 + g_menuCtx->f4FA] * 16 + (s1 + g_menuCtx->f4F9 * 0xC00) + 1];
                    } else {
                        v = *(unsigned short *)((char *)D_9BF240 + o + (g_menuCtx->f4F9 << 10) + (((g_menuCtx->f4FA << 8) + g_menuCtx->tbl[g_menuCtx->f4F9 * 16 + s2] * 16) * 2) + 2);
                    }
                    *(unsigned short *)((char *)D_9BF240 + s0 * 2 + (D_3998A0[g_menuCtx->f0] << 10) + ((g_menuCtx->f20 << 8) + g_menuCtx->tbl[D_3998A0[g_menuCtx->f0] * 16 + a2] * 16) * 2 + 2) = v;
                    FUN_00205390(s2, s3);
                }
            }
        }
    }
    FUN_00205210();
}
#pragma pop
