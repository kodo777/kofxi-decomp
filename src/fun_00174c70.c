#include "symbols.h"

/* FUN_00174c70 0x174C70, 128 bytes */
void FUN_00174c70(int a0, int a1, int s)
{
    if (!(g_9bdae0 & 2)) {
        s = g_sceneId & 0xFF00;
        if (s != 0) {
            if (s != 0x300) {
                if (g_9bda70 & 0x40) {
                    FUN_00174cf0(a0, a1, s);
                }
            } else {
                FUN_00174f40(a0, a1, s);
            }
        }
    }
}
