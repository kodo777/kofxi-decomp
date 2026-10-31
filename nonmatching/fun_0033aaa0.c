/* NON-MATCHING best attempt: best 89.0%: target uses daddiu a1,0,6 and beq/nop/b + beql layout; ours addiu and bnel. Tried int/long/long long/void* for v, else-if, nested, early returns */
#include "symbols.h"

/* FUN_0033aaa0 0x33AAA0, 160 bytes */
void *FUN_0033aaa0(unsigned *p, void *v)
{
    if (g_gameMode != 8) {
    } else if (g_9cb240 != 2 && g_9cb241 != 11 && g_9cb243 == 1 && g_9bdb57[((p[55] & 0xc) >> 2) * 0x248] == 0) {
        v = (void *)6;
    }
    return v;
}
