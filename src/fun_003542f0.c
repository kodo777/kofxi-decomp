#include "symbols.h"
#include "challenge.h"

/* fun_003542f0 0x3542F0, 112 bytes */
void FUN_003542f0(void)
{
    FUN_0015c2f0();
    scene_setCurrent((int)FUN_0030da70);
    FUN_0014b030();
    FUN_0033ba10();
    FUN_00353500();
    if (g_challenge.b00 == 0x13) {
        g_challenge.b0a = 0xC;
        FUN_0013b720();
    }
    FUN_00305940();
}
