#include "symbols.h"

extern unsigned char  g_9bb818;
extern unsigned short g_9bda88;
extern unsigned char  g_9bdaa0;
extern unsigned char  g_9bb6d0[];  /* stride 80, byte at +0x24 */
extern unsigned short g_9bb6b0[];
extern unsigned short g_9bb6b8[];
extern unsigned char  g_9bb6a8[];
extern unsigned short g_9bb6c0[];
extern unsigned char  g_gameMode;
extern int FUN_0017c330(int);
extern int FUN_0017c410(int);

/* FUN_0017c0a0 0x17C0A0, 528 bytes */
void FUN_0017c0a0(void)
{
    int i;
    int j;

    g_9bb818 = 0;
    g_9bda88 = g_9bda88 & 3;
    for (i = 0; i < g_9bdaa0; i++) {
        for (j = 0; j < 2; j++) {
            if ((g_9bdb00 & (1 << i)) && (g_9bda88 & (1 << j))) {
                if (g_gameMode == GM_ENDLESS) {
                    if (FUN_0017c410(*(unsigned short *)(g_9bdb50 + i * 0x248 + 0x14)) < 10) {
                        (&g_9bda58)[i] |= 2;
                        g_9bb6d0[i * 80 + 0x24] = 0;
                        g_9bb6b0[i] = 0;
                        g_9bb6b8[i] = 0;
                        g_9bb6a8[i] = 0;
                        g_9bb6c0[i] = 0;
                    }
                } else if (j == 0) {
                    if (FUN_0017c330(*(int *)(g_9bdb50 + i * 0x248 + 0x44)) < 10) {
                        (&g_9bda58)[i] |= 1;
                        g_9bb6d0[i * 80 + 0x24] = 0;
                        g_9bb6b0[i] = 0;
                        g_9bb6b8[i] = 0;
                        g_9bb6a8[i] = 0;
                        g_9bb6c0[i] = 0;
                    }
                } else {
                    if (FUN_0017c410(*(unsigned short *)(g_9bdb50 + i * 0x248 + 0x14)) < 10) {
                        (&g_9bda58)[i] |= 2;
                        g_9bb6d0[i * 80 + 0x24] = 0;
                        g_9bb6b0[i] = 0;
                        g_9bb6b8[i] = 0;
                        g_9bb6a8[i] = 0;
                        g_9bb6c0[i] = 0;
                    }
                }
            }
        }
    }
}
