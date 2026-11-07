#include "symbols.h"

extern unsigned short g_9bda88;
extern int FUN_0017c410(int);

/* FUN_0019ecc0 0x19ECC0, 224 bytes */
void FUN_0019ecc0(void)
{
    int i;
    int v;

    g_9bda88 = g_9bda88 & 0xFFFD;
    if (g_gameMode == 0 || g_gameMode == 6) {
        for (i = 0; i < 4; i++) {
            if (g_9bdb10 & (1 << i)) {
                v = FUN_0017c410(g_sides[i].h14);
                if (v < 10) {
                    g_9bda88 = g_9bda88 | 2;
                    g_4155d0 = v + 1;
                    g_9bb820[i] = v;
                }
            }
        }
    }
}
