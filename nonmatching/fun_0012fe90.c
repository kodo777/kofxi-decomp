/* NON-MATCHING best attempt: best 97.5%: only old/n register swap (a2/a3) in the first loop differs; tail needs do-while; tried decl order, int copies */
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
            if (n < old) {
                p = &g_4155b0[i][j];
                c = *p;
                if (c >= n && c < old) *p = c + 1;
                else if (old == c) *p = n;
            } else if (old < n) {
                p = &g_4155b0[i][j];
                c = *p;
                if (n >= c && old < c) *p = c - 1;
                else if (old == c) *p = n;
            }
        }
    }
    g_415598 = 1;
    for (i = 0; i < 6; i++) {
        p = g_415510[i];
        k = 0;
        do {
            p[0] = 0;
            k++;
            p[1] = 0;
            p += 2;
        } while (k < 9);
    }
}
