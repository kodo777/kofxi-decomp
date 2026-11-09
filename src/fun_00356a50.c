#include "symbols.h"

extern unsigned char g_1dfbed2;
extern short g_1dfbf0a;
extern float g_1dfbed4;
extern int FUN_003114d0(void);

/* FUN_00356a50 0x356A50, 304 bytes */
int FUN_00356a50(void)
{
    switch (g_1dfbed2) {
    case 0:
        g_1dfbf0a = -1;
        g_1dfbed8 = 1;
        g_1dfbed4 = 420.0f;
        g_1dfbeda = 10;
        g_1dfbed2 = g_1dfbed2 + 1;
        break;
    case 1:
        if (g_9e9738 == 0) {
            if (g_sceneId == 0x303) {
                g_1dfbed4 = g_1dfbed4 - 0.016666668f;
                if (g_1dfbed4 < 0.0f) {
                    g_1dfbed4 = 0.0f;
                    return 2;
                }
            }
            if (g_1d4d918 & 0x80) {
                unsigned char t;
                if (g_9e9720 == FUN_003114d0()) {
                    t = g_1dfbeda - 1;
                    g_1dfbeda = t;
                    return t == 0;
                }
                return 2;
            }
        }
        break;
    default:
        break;
    }
    return 0;
}
