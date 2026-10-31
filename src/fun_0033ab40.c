#include "symbols.h"

extern signed char g_9bdb53[]; /* 0x9BDB53, 0x248 stride */

/* FUN_0033ab40 0x33AB40, 208 bytes */
void FUN_0033ab40(void)
{
    if (g_gameMode == 8) {
        switch (g_9cb244) {
        case 2:
            g_1dde8d8 = 60;
            break;
        case 3:
            if (g_9cb240 == 0 && g_9cb241 != 11) {
                signed char side = g_9e9748 ^ 1;
                int off = side * 0x248;
                *(short *)(g_9bdcaa + off + (g_9bdb53[off] << 5)) = -1;
            }
            break;
        }
    }
}
