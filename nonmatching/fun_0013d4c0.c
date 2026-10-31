/* NON-MATCHING best attempt: 99.5%: only slt temp differs (target slt at,v1,a0; ours slt v1,v1,a0). Tried do-while/!(||)/unsigned char param/nested if/for-continue; all same */
#include "symbols.h"

/* FUN_0013d4c0 0x13D4C0, 80 bytes */
int FUN_0013d4c0(int a)
{
    int i;
    int v = a & 0xff;

    for (i = 0; i < 20; i++) {
        if (g_3dcb70[i] < v || v < 0) continue;
        break;
    }
    if (i == 20) i = 19;
    return i;
}
