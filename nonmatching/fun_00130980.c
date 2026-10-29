/* NON-MATCHING best attempt: 98.6%: unchanged after retry (not struct-related): saved-reg rotation (target s0=j,s1=dst,s2=base,s3=i*6; ours s0=dst,s1=base,s2=i*6,s3=j) and temp regs. Retry tried: unused int param (callers pass 0; kept), explicit dst pointer (89.5%), block-scoped j, do-while j (93.2%), swapped compare operands. Earlier: decl orders, zero loop a+=7, int cast. */
#include "symbols.h"

extern signed char g_35c4a0[11][3];   /* 0x35C4A0 */
extern unsigned short g_415ae0[9][4][3]; /* 0x415AE0 */
void  FUN_00132240(void);             /* 0x132240 */
float rand_unitFloat(void);             /* 0x19F120 */

/* FUN_00130980 0x130980, 512 bytes */
void FUN_00130980(int arg)
{
    signed char sel = -1;
    char used[21];
    char *p;
    int i, n, a, k, j;

    FUN_00132240();
    for (i = 0; i < 4; i++) {
        for (a = 0; a < 21; a += 7)
            for (k = 0; k < 7; k++)
                used[a + k] = 0;
        for (j = 0; j < 9; j++) {
            unsigned char r = (int)(11.0f * rand_unitFloat());
            int t = r;
            for (n = 0; n < 11; n++, t++) {
                unsigned char idx = t % 11;
                int ok = 1;
                for (k = 0; k < i; k++) {
                    if (g_35c4a0[idx][0] == g_415ae0[j][k][0])
                        ok = 0;
                }
                if (ok && used[idx] == 0) {
                    sel = idx;
                    used[idx] = 1;
                    break;
                }
            }
            if (sel == -1)
                sel = r;
            g_415ae0[j][i][0] = g_35c4a0[sel][0];
            g_415ae0[j][i][1] = g_35c4a0[sel][1];
            g_415ae0[j][i][2] = g_35c4a0[sel][2];
        }
    }
}
