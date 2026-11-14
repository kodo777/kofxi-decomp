/* NON-MATCHING best attempt: best 87.8%: spilled arg1&0xff and flag are sq (use long long locals, confirmed), but param regs s4/s5 swap vs target (s5=a0, s4=a1 moves), extra dsll32/dsra32 when narrowing ull->int, t0 allocated a4 not t0, loop-var regs differ; 6 attempts */
#include "symbols.h"
#include "menuctx.h"

extern unsigned char D_3998A0[]; /* 0x3998A0 */
extern unsigned short D_9BF240[]; /* 0x9BF240 */
extern unsigned short *g_1c09bf0; /* 0x1C09BF0 */
extern void FUN_00205390(int a, int b);
extern void FUN_00205210(void);

/* FUN_00205ea0 0x205EA0, 752 bytes */
void FUN_00205ea0(int s5, int s4)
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
        c = (unsigned char)s4;
        t0 = 1;
        a3 = 1;
        if (g_menuCtx->f20 == g_menuCtx->f4FA) {
            if (D_3998A0[g_menuCtx->f0] == g_menuCtx->f4F9) a3 = 0;
        }
        if (a3 == 0 && g_menuCtx->f4FF == 0) t0 = 0;
        flag = t0 != 0;
        for (s3 = g_menuCtx->f4FB; s3 < g_menuCtx->f4FD + 1 && (s0 = s5 & 0xFF) < 15; s3++, s5 = (s5 + 1) & 0xFF) {
            s4 = c;
            s1 = g_menuCtx->f4FC << 8;
            for (s2 = g_menuCtx->f4FC; s2 < g_menuCtx->f4FE + 1 && (a2 = s4 & 0xFF) < g_menuCtx->f501; s2++, s1 += 256, s4 = (s4 + 1) & 0xFF) {
                if (flag != 0 || s0 < g_menuCtx->f4FB || g_menuCtx->f4FD < s0 || a2 < g_menuCtx->f4FC || g_menuCtx->f4FE < a2) {
                    unsigned short v;
                    if (g_menuCtx->f4FF != 0) {
                        v = *(unsigned short *)((char *)g_1c09bf0 + s3 * 2 + ((g_menuCtx->tbl[g_menuCtx->f4F9 * 16 + g_menuCtx->f4FA] * 16 + g_menuCtx->f4F9 * 0xC00 + s1) * 2) + 2);
                    } else {
                        v = *(unsigned short *)((char *)D_9BF240 + s3 * 2 + (g_menuCtx->f4F9 << 10) + (((g_menuCtx->f4FA << 8) + g_menuCtx->tbl[g_menuCtx->f4F9 * 16 + s2] * 16) * 2) + 2);
                    }
                    *(unsigned short *)((char *)D_9BF240 + s0 * 2 + (D_3998A0[g_menuCtx->f0] << 10) + ((g_menuCtx->f20 << 8) + g_menuCtx->tbl[D_3998A0[g_menuCtx->f0] * 16 + a2] * 16) * 2 + 2) = v;
                    FUN_00205390(s2, s3);
                }
            }
        }
    }
    FUN_00205210();
}
