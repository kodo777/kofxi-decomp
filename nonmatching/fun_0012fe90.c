/* NON-MATCHING best attempt: best 99.1%: first loop now matches: 'old > n' (old first in the hoisted compare: its u8->int copy created later -> a2, rule part 2) and 'c <= n' in the 2nd branch (fused at-compare, frees v1 for c); only the tail clear loop differs: full rotation row/p/k target a3/a2/a0, ours a2/a0/a3 -> k (counter) is created before row and p, breaks rule part 1 creation order (k numbered early regardless of position). Tried: k=0 before p= (fixes instruction order, not colours), block-scope int k, explicit row ptr q (94.5%), indexed for-loop (unrolled, 88%), n assigned before old (worse). Next: permuter on tail, opt_common_subs off, tail as static inline helper */
#include "symbols.h"

extern unsigned char g_4155b0[4][3];
extern unsigned char g_415510[6][22];

/* FUN_0012fe90 0x12FE90, 352 bytes */
void FUN_0012fe90(unsigned int a, int b)
{
    int i, j, k;
    unsigned char old, c, n;
    unsigned char *p;

    old = g_4155b0[(a & 0xc) >> 2][(a & 0x30) >> 4];
    n = b;
    if (b < 0) n = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (old > n) {
                p = &g_4155b0[i][j];
                c = *p;
                if (c >= n && c < old) *p = c + 1;
                else if (old == c) *p = n;
            } else if (old < n) {
                p = &g_4155b0[i][j];
                c = *p;
                if (c <= n && old < c) *p = c - 1;
                else if (old == c) *p = n;
            }
        }
    }
    g_415598 = 1;
    for (i = 0; i < 6; i++) {
        k = 0;
        p = g_415510[i];
        do {
            p[0] = 0;
            k++;
            p[1] = 0;
            p += 2;
        } while (k < 9);
    }
}
