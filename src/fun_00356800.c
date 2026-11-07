#include "symbols.h"
#include "challenge.h"

extern int FUN_003114d0(void);

/* FUN_00356800 0x356800, 192 bytes */
int FUN_00356800(void)
{
    switch (g_challenge.step) {
    case 0:
        g_challenge.perSide[g_9e9720] = 0;
        g_challenge.step = g_challenge.step + 1;
        break;
    case 1:
        if (g_1d4d918 & 0x80) {
            if (g_9e9720 == FUN_003114d0()) {
                return 1;
            }
            return 2;
        }
        if (g_1d4d918 & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}
