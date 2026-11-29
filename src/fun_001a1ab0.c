#include "symbols.h"

extern signed char g_9e9768;
extern unsigned char g_9e9778;

/* FUN_001a1ab0 0x1A1AB0, 320 bytes */
int FUN_001a1ab0(void)
{
    int r;

    if (g_9e9478) {
        r = 0;
    } else {
        r = FUN_001a2ca0();
    }
    if (g_9e9728 != 0) {
        if (g_9e9728 < 0) {
            g_9e9728 += 1;
        }
        return 0;
    } else {
        if (r == 1) {
            if (g_9e9778 == 0 && (g_9e9768 & 1)) {
                g_9e9768 &= ~1;
                g_9e9778 = 1;
            }
        } else if (r == 2) {
            g_9e9768 |= 1;
            if (g_9e9778 == 0 && (g_9e9768 & 2)) {
                g_9e9768 &= ~2;
                g_9e9778 = 1;
            }
        } else {
            g_9e9768 |= 3;
        }
        if (g_9e9778 != 0) {
            sys_softReset();
        }
        return 0;
    }
    if (g_9e9728 < 0) {
        g_9e9728 += 1;
    }
    return 0;
}
