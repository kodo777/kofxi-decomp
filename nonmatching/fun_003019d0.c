/* NON-MATCHING best attempt: best 93.1%: parked retry 2026-11-27 no gain. Tried: int slot=arg0&0xff + #pragma opt_common_subs off (49.5%, kills slot*0x60 CSE, 2 saved regs); separate int *p=&g_1cb0cb0[slot] for 2nd store (93.1%, same andi); static inline set_bufs(int i,int v) for the two stores (70.7%, CSEs slot*4 into s0). Remaining: andi v1,s1,0xff re-emitted before the stores; register-only candidate for permuter. */
#include "symbols.h"

/* gfx_loadTextureSlot 0x3019D0, 240 bytes */
void gfx_loadTextureSlot(int arg0, int arg1)
{
    unsigned char slot = arg0;

    FUN_001014c8(g_1cc2180 + slot * 0x60, (short)((slot << 9) + 0x3480), 4, 0x13, 0, 0, 0x100, 0x200);
    FUN_001014c8(g_1cc1e80 + slot * 0x60, (short)(slot * 4 + 0x3e80), 1, 0, 0, 0, 0x10, 0x10);
    g_1cb0ce0[slot] = arg1;
    g_1cb0cb0[slot] = arg1 + 0x400;
    gfx_resetUiPacketPtr();
    gfx_clearUiQuadQueue();
}
