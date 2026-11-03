#include "symbols.h"

extern int FUN_003114d0(void);

/* fun_00354160 0x354160, 112 bytes */
int FUN_00354160(void)
{
    if (g_1d4d918 & 0x80) {
        if (g_9e9720 == FUN_003114d0()) {
            return 1;
        }
        return 2;
    }
    if (g_1d4d918 & 0x40000) {
        return 2;
    }
    return 0;
}
