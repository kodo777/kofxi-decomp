/* NON-MATCHING best attempt: best 93.1%: parked 2026-12-12 no gain. Not a colouring-order (rule step 2) difference: ours has an extra node (andi v1,s1,0xff re-zero-extends the uchar after the calls), so it breaks the 'which values exist' part (CSE/copy-prop), not select order; t0-t3 vs a4-a7 is only ABI naming. Tried: uchar parameter (worse, extra move + s3 saved); int slot=arg0&0xff no pragma (CSEs slot*4 into s0 across calls); off=slot*4 byte-offset stores (same CSE). Target recomputes sll a0,s1,2 from s1 with no andi: needs a uchar whose zero-extension is known after calls without a long-lived slot*4; permuter candidate. */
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
