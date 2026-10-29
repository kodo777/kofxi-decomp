#include "symbols.h"

/* FUN_00306fe0 0x306FE0, 96 bytes */
extern signed char s_404658[2][6];

void FUN_00306fe0(void)
{
    int i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            if (g_gameMode == s_404658[i][j]) {
                g_1dde800 = j;
                g_1dde7f8 = i;
                return;
            }
        }
    }
}
