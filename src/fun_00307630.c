/* The scratchpad command list is one object: head tag at 0x700000C0, 192-byte packets from 0x700000D0.
   The declared struct is what makes the packet stores alias the head store (same as pause_flushCommandListPacket). */
#define g_700000c0 g_700000c0_symbols_h
#include "symbols.h"
#undef g_700000c0
#include "ee_hw.h"

typedef union { __int128 q; int w[4]; } Tag;
typedef struct { Tag tag; Tag data[11]; } Packet;
typedef struct { Tag head; Packet pkt[64]; } CommandList;
extern CommandList g_700000c0;

/* gfx_flushStillPacket 0x307630, 160 bytes */
/* desc: Terminates the still image packet, sends it by DMA, waits for it to finish and resets the packet. */
void gfx_flushStillPacket(void)
{
    g_700000c0.head.q = 0;
    g_700000c0.head.w[0] = g_1d11db0 * 12 + 0x10000000;
    g_700000c0.pkt[g_1d11db0].tag.q = 0;
    g_700000c0.pkt[g_1d11db0].tag.w[0] = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (EE_HW_R32(D2_CHCR) & 0x100) {}
    gfx_resetStillPacket();
}
