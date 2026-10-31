/* NON-MATCHING best attempt: best 99.1%: (r + n) % 11 instead of a separate t++ counter fixed all temp regs (t1/t2). Left: saved-reg rotation only, j gets s3 (target s0; dst/base/i*6 shift down by one). Tried this round: flat [36][3] j*4+i indexing (much worse, breaks strength reduction). Earlier: unused int param, explicit dst ptr (89.5%), block-scoped j, do-while j (93.2%), swapped compares, decl orders, zero loop a+=7, int cast. Next: decl-order sweep again on top of the (r+n) version, permuter from this base. */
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
            for (n = 0; n < 11; n++) {
                unsigned char idx = (r + n) % 11;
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
