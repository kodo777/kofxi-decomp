/* The command list is one object: head tag at 0x1DA2AA0, 192-byte packets from 0x1DA2AB0.
   The declared struct is what makes the packet stores alias the head store (same as pause_flushCommandListPacket). */
#define g_1da2aa0 g_1da2aa0_symbols_h
#include "symbols.h"
#undef g_1da2aa0
#include "ee_hw.h"

typedef union { __int128 q; int w[4]; } Tag;
typedef struct { Tag tag; Tag data[11]; } Packet;
typedef struct { Tag head; Packet pkt[64]; } CommandList;
extern CommandList g_1da2aa0;

/* gfx_flushPrintPacket 0x31EA90, 160 bytes */
/* desc: Terminates the print-text packet, sends it by DMA and waits for it to finish. */
void gfx_flushPrintPacket(void)
{
    g_1da2aa0.head.q = 0;
    g_1da2aa0.head.w[0] = g_1da2a90 * 12 + 0x10000000;
    g_1da2aa0.pkt[g_1da2a90].tag.q = 0;
    g_1da2aa0.pkt[g_1da2a90].tag.w[0] = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1da2aa0);
    while (EE_HW_R32(D2_CHCR) & 0x100) {}
}
