/* NON-MATCHING best attempt: best 95.3% (was 87.8%): fixes: f502 not f501 (lbu 0x502); params unsigned char (drops dsll32/dsra32, s4=c narrows with andi); for-increments in target order (s5++,s3++ / s4++,s1+=256,s2++) 89.5->91.5; per-outer-iteration local o = s3<<1 stops strength reduction of s3*2, size now equal 752, 95.3. Remaining: s-reg assignment is one off (ours s6=a0/s5=a1/s4=s3/s3=s2/s2=s1 vs target s5/s4/s3/s2/s1; o lands in s1 not s6), t0 allocated a4, flag sq scheduled before sll, slt at vs slt v1 on f4FD<s0. Next: try local declaration order / declare o at function scope, register hints; 3 attempts */
/* NON-MATCHING best attempt: best 87.8%: spilled arg1&0xff and flag are sq (use long long locals, confirmed), but param regs s4/s5 swap vs target (s5=a0, s4=a1 moves), extra dsll32/dsra32 when narrowing ull->int, t0 allocated a4 not t0, loop-var regs differ; 6 attempts */
#include "symbols.h"
#include "menuctx.h"

extern unsigned char D_3998A0[]; /* 0x3998A0 */
extern unsigned short D_9BF240[]; /* 0x9BF240 */
extern unsigned short *g_1c09bf0; /* 0x1C09BF0 */
extern void FUN_00205390(int a, int b);
extern void FUN_00205210(void);

/* FUN_00205ea0 0x205EA0, 752 bytes */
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
            int o = s3 << 1;
            s4 = c;
            s1 = g_menuCtx->f4FC << 8;
            for (s2 = g_menuCtx->f4FC; s2 < g_menuCtx->f4FE + 1 && (a2 = s4) < g_menuCtx->f502; s4++, s1 += 256, s2++) {
                if (flag != 0 || s0 < g_menuCtx->f4FB || g_menuCtx->f4FD < s0 || a2 < g_menuCtx->f4FC || g_menuCtx->f4FE < a2) {
                    unsigned short v;
                    if (g_menuCtx->f4FF != 0) {
                        v = *(unsigned short *)((char *)g_1c09bf0 + o + ((g_menuCtx->tbl[g_menuCtx->f4F9 * 16 + g_menuCtx->f4FA] * 16 + g_menuCtx->f4F9 * 0xC00 + s1) * 2) + 2);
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
