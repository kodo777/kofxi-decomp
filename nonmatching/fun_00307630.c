/* NON-MATCHING best attempt: best 94.5%: addiu %lo(g_700000d0) still scheduled before lui 0x1000 (target: after lui hi(g_1d11db0)). Parked retry tried: 192-byte record struct view of g_700000d0 indexed by n (94.5%, same), volatile on both g_700000c0 stores (94.5%, same), n*192 + (int)g_700000d0 operand swap (worse, regs swap). Insensitive to volatility/indexing form; next: permuter */
/* this attempt keeps its own declaration of FUN_0010cee0 (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define FUN_0010cee0 FUN_0010cee0_symbols_h
#include "symbols.h"
#include "ee_hw.h"
#undef FUN_0010cee0
extern void FUN_0010cee0(int, void *);

/* FUN_00307630 0x307630, 160 bytes */
void FUN_00307630(void)
{
    int *p;
    int off;
    g_700000c0 = 0;
    off = g_1d11db0 * 12;
    *(int *)&g_700000c0 = off + 0x10000000;
    p = (int *)(g_700000d0 + off * 16);
    *(__int128 *)p = 0;
    *p = 0x70000000;
    FUN_0010cee0(0, p);
    FUN_00102810(g_9be688, &g_700000c0);
    while (EE_HW_R32(D2_CHCR) & 0x100) {}
    gfx_resetStillPacket();
}
