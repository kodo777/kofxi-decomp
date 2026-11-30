#include "symbols.h"

extern signed char g_9e9768;
extern unsigned char g_9e9778;

/* sys_checkSoftReset 0x1A1AB0, 320 bytes */
/* desc: Watches the held button combination on either pad from the main loop and performs a soft reset when it is newly pressed. */
int sys_checkSoftReset(void)
{
    int r;

    if (g_9e9478) {
        r = 0;
    } else {
        r = sys_getSoftResetPad();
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
