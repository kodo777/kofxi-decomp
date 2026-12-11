/* NON-MATCHING best attempt: best 98.5%: loops 1-3 match (loop 2/3 as 2D-array for loops g_4155a0/b0[4][3], loop 3 store a[i][j] = b[i][j] = ...; loop 1 pointer do-while). Only loop 4 registers differ: ours n/k/m/b/a = $10/$9/$8/$7/$6, target exactly reversed (n $6, m $7, k $8, a $9, b $10). Rule part broken: select order -- target colours n (and the counters) before the strength-reduced row pointers, i.e. n must be the last-created vreg, newer than the SR pointers; no source order does that (n=6 at top hoists it; explicit pb/pa pointers assigned before n = 6 gave no register change, 96.2%; reused i/j with uchar n 86.7%). Next: make n coalesce with a later temp (c = n; store c; n = c + 1), or opt_strength_reduction/opt_common_subs pragmas on loop 4. */
#include "symbols.h"

extern unsigned char g_415508;
extern unsigned char g_415510[6][22];
extern unsigned char g_4155a0[4][3];
extern unsigned char g_4155b0[4][3];

/* FUN_0012f7f0 0x12F7F0, 368 bytes */
void FUN_0012f7f0(void)
{
    int i, j;
    int n;
    int k, m;

    unsigned char *row, *p;

    i = 0;
    row = g_415510[0];
    do {
        j = 0;
        p = row;
        do {
            p[0] = 0;
            j++;
            p[1] = 0;
            p += 2;
        } while (j < 11);
        i++;
        row += 22;
    } while (i < 6);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            g_4155b0[i][j] = 0x80;
            g_4155a0[i][j] = 0x80;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            g_4155a0[i][j] = g_4155b0[i][j] = i + ((unsigned char *)&g_sides[i])[0x15c + j * 0x20] * 2;
        }
    }
    n = 6;
    for (k = 0; k < 4; k++) {
        for (m = 0; m < 3; m++) {
            if (g_4155b0[k][m] == 0x80) {
                g_4155b0[k][m] = n;
                g_4155a0[k][m] = n;
                n++;
            }
        }
    }
    g_415598 = 0;
    g_415508 = 0;
}
