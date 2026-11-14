#include "symbols.h"

/* FUN_001755e0 0x1755E0, 192 bytes */
void FUN_001755e0(unsigned char *a, void *b)
{
    if (!(g_9bdae0 & 1)) {
        if (g_sceneId & 0xFF00) {
            if (a[0] == 0) {
                if (a[1] == 0) {
                    FUN_001756a0(b);
                } else {
                    FUN_001756b0(b);
                }
            }
        } else if (g_sceneId == 8 && g_settings.b08 != 1) {
            if (a[0] == 0) {
                if (a[1] == 0) {
                    FUN_001756a0(b);
                } else {
                    FUN_001756b0(b);
                }
            }
        }
    }
}
