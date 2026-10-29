/* NON-MATCHING best attempt: CW folds 999.0f/255.0f (original keeps runtime div.s of lui immediates); same blocker as 0x14AAF0/0x14AB80; 2 attempts, also id-compare shape/regalloc differ */
#include "symbols.h"

/* FUN_0014aa00 0x14AA00, 240 bytes */
int FUN_0014aa00(unsigned int arg0)
{
    unsigned int id = arg0 & 0xFFFF;
    unsigned int v;
    float f;
    if (id == 0x10F || id == 0x110 || (id - 0x112) < 2) {
        v = 0xDC;
    } else {
        v = 0xE6;
    }
    f = (float)999 / (float)255 * (float)v - (float)g_35e0e0[g_9cb26b & 7];
    if (f < 0.0f) {
        f = 0.0f;
    }
    return (int)(f - 999.0f);
}
