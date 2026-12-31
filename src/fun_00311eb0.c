/* symbols.h declares g_1d4d960 as a bare __int128; here it is the whole command list (head tag + 64 packets).
   The declared struct is what makes the packet stores alias the head store (separate symbols schedule differently). */
#define g_1d4d960 g_1d4d960_symbols_h
#include "symbols.h"
#undef g_1d4d960
#include "ee_hw.h"

extern void pause_resetCommandListPacket(void);

typedef union { __int128 q; int w[4]; } Tag;
typedef struct { Tag tag; Tag data[11]; } Packet;
typedef struct { Tag head; Packet pkt[64]; } CommandList;
extern CommandList g_1d4d960;

/* pause_flushCommandListPacket 0x311EB0, 160 bytes */
/* desc: Terminates the command list packet, sends it by DMA, waits for it to finish and resets the packet. */
void pause_flushCommandListPacket(void)
{
    g_1d4d960.head.q = 0;
    g_1d4d960.head.w[0] = g_1d4d948 * 12 + 0x10000000;
    g_1d4d960.pkt[g_1d4d948].tag.q = 0;
    g_1d4d960.pkt[g_1d4d948].tag.w[0] = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1d4d960);
    while (EE_HW_R32(D2_CHCR) & 0x100) {}
    pause_resetCommandListPacket();
}
