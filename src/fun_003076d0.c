#include "symbols.h"

extern int g_1d11db8;
extern char g_1d11d50[];
void FUN_001017f0(void *p, int a);
void FUN_00101150(int a, int b);
void FUN_00307390(unsigned a, unsigned b);
void FUN_00307630(void);

/* FUN_003076d0 0x3076D0, 304 bytes */
void FUN_003076d0(void)
{
    unsigned j, i;
    unsigned off;

    FUN_00307610();
    i = 0;
    off = 0;
    do {
        j = 0;
        do {
            FUN_001014c8(g_1d11d50, (g_1d11db0 << 9) + 0x3480, 4, 0, 0, 0, 0x80, 0x80);
            FUN_0010cee0(0);
            FUN_001017f0(g_1d11d50, g_1d11db8 + ((j + off) << 16));
            FUN_00101150(0, 0);
            FUN_00307390(j, i);
            g_1d11db0 = g_1d11db0 + 1;
            if (g_1d11db0 == 2) {
                FUN_00307630();
                g_1d11db0 = 0;
            }
            j++;
        } while (j < 5);
        i++;
        off += 5;
    } while (i < 4);
    FUN_00307630();
    g_1d11db0 = 0;
}
