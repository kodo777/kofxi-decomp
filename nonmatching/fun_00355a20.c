/* NON-MATCHING best attempt: best 76.3%: case 1 matches; case 0 (state byte==0) schedules differently: target loads g_challenge.flags first, ori 0x1000 hoisted before stores, ori 0x40 separate, and switch emits 'beqz;nop' not beqzl. Tried switch, if/else order, |= split, local temp, folded ors. */
#include "symbols.h"
#include "challenge.h"

/* FUN_00355a20 0x355A20, 288 bytes */
int FUN_00355a20(void)
{
    unsigned int f;

    switch (g_challenge.step) {
    case 0:
        g_challenge.flags |= 0x1000;
        g_challenge.w18 = 8;
        g_challenge.b44 = 0x8F;
        g_challenge.flags |= 0x40;
        g_challenge.b09 = 10;
        g_challenge.step += 1;
        break;
    case 1:
        f = g_challenge.w0c;
        if (f & 0x10000) {
            g_challenge.w0c = f & 0xFFFEFFFF;
            g_challenge.w24 += 1;
            if ((int)g_challenge.w24 >= 10) {
                g_challenge.h32 = 0x800;
                g_challenge.step = 0xFF;
                return 1;
            }
        }
        f = g_1d4d918;
        if ((f & 0x80) || (f & 0x40000)) {
            return 2;
        }
        break;
    }
    return 0;
}
