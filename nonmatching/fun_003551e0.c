/* NON-MATCHING best attempt: best 81.4%: only state-0 store/load scheduling differs (target: lw ee4 hoisted above sw ef4, then or, sw ee4, sb eda, sb ed2); tried |= order, temp for ee4, volatile ef4, if/else vs switch */
#include "symbols.h"

extern unsigned char g_1dfbed2;
extern int g_1dfbee4;
extern int g_1dfbef4;
extern int FUN_003114d0(void);

/* FUN_003551e0 0x3551E0, 224 bytes */
int FUN_003551e0(void)
{
    unsigned char t;
    int u;
    switch (g_1dfbed2) {
    case 0:
        u = g_1dfbee4;
        g_1dfbef4 = 0;
        g_1dfbee4 = u | 0x200000;
        g_1dfbeda = 3;
        g_1dfbed2 = g_1dfbed2 + 1;
        break;
    case 1:
        if (g_1d4d918 & 0x80) {
            if (g_9e9720 == FUN_003114d0()) {
                t = g_1dfbeda - 1;
                g_1dfbeda = t;
                return t == 0;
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
