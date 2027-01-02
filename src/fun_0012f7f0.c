#include "symbols.h"

extern unsigned char g_415508;
extern unsigned char g_415510[6][22];
extern unsigned char g_4155a0[4][3];
extern unsigned char g_4155b0[4][3];

/* gfx_initDepthRanks 0x12F7F0, 368 bytes */
/* desc: Gives every side member a starting draw depth rank (and a saved copy) from the member order and clears the depth counters. */
void gfx_initDepthRanks(void)
{
    unsigned char *pb, *pa;
    int i, j;
    int k, m;
    int n;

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
    k = 0;
    pb = g_4155b0[0];
    pa = g_4155a0[0];
    for (; k < 4; k++) {
        for (m = 0; m < 3; m++) {
            if (pb[m] == 0x80) {
                pb[m] = n;
                pa[m] = n;
                n++;
            }
        }
        pb += 3;
        pa += 3;
    }
    g_415598 = 0;
    g_415508 = 0;
}
