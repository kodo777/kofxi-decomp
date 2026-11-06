#include "symbols.h"
#include "challenge.h"

int FUN_0019fd20(int a0, int a1) {
    if ((short)a0 < 0) return a0;
    if (g_gameMode != 7) return a0;
    if (((a1 & 0xc) >> 2) != g_9e9720) return a0;
    if ((g_sceneId & 0xff00) == 0x100) return a0;
    if ((int)g_challenge.w1c > 0) {
        a0 = (short)(a0 * (short)g_challenge.w1c);
    }
    return a0;
}
