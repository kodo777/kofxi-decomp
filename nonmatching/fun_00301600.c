/* NON-MATCHING best attempt: restore saved 99.0% best (the 89.0% j-IV file had been left in nonmatching); further j-IV/explicit pointer/do-while variants not better. */
/* NON-MATCHING best attempt: best 99.0%: base still s4 (target s0, shares n's reg), induction temps s3..s0 (target s4..s1). Parked-tier retry 2026-11-27 tried, all 99.0 unless noted: static inline loop-body helper setup_one(i, base); i=1 assigned before base; register int base; g_1cb0cb0[i] = g_1cb0ce0[i] + 0x400 (forwarded, same code); base + (i-1)*0x20400 with base local (85.8, extra reg). Pragma sweep: no gain. Earlier: i/base decl order, char* base, int param as base (85.8), base in inner block, signed i. Untried: explicit store-pointer locals, do-while with if (n >= 2) guard. */
#include "symbols.h"
#include "perm.h"

extern unsigned int g_1cb0c58;
extern int g_1cb0c88, g_1cb0cd0, g_1cb0c98;
extern int g_1cb0ca0, g_1cb0cd8;
extern char g_1cc1e20[], g_1cc1dc0[], g_1cc1d60[], g_1cc1d00[];
extern char D_00E2D880[];
extern char g_1cc21e0[], g_1cc1ee0[];

static inline void setup_one(int i, int base)
{
    FUN_001014c8(g_1cc2180 + i * 0x60, 0x3480 + i * 0x200, 4, 0x13, 0, 0, 0x100, 0x200);
    FUN_001014c8(g_1cc1e80 + i * 0x60, 0x3E80 + i * 4, 1, 0, 0, 0, 0x10, 0x10);
    g_1cb0ce0[i] = base;
    g_1cb0cb0[i] = g_1cb0ce0[i] + 0x400;
}

/* FUN_00301600 0x301600, 656 bytes */
void FUN_00301600(unsigned char n)
{
    int i;

    FUN_001014c8(g_1cc2180, 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
    FUN_001014c8(g_1cc1e80, 0x3E80, 1, 0, 0, 0, 0x10, 0x10);
    g_1cb0ce0[0] = (int)D_00E2D880;
    g_1cb0cb0[0] = (int)D_00E2D880 + 0x400;
    g_1cb0c58 = n;
    {
    register int base = g_1cb0c80;
    /* PERM region: register allocation in the slot loop (99.0%: j-IV and pointer variants not better) */
    PERM_RANDOMIZE(
    for (i = 1; i < g_1cb0c58; i++) {
        setup_one(i, base);
        base += 0x20400;
    }
    )
    }
    FUN_001014c8(g_1cc1e20, 0x3480, 10, 0x13, 0, 0, 0x280, 0x1e0);
    FUN_001014c8(g_1cc1dc0, 0x3E80, 1, 0, 0, 0, 0x10, 0x10);
    g_1cb0cd8 = g_1cb0c90;
    g_1cb0ca0 = g_1cb0c90 + 0x400;
    FUN_001014c8(g_1cc1d60, 0x3480, 10, 0x13, 0, 0, 0x280, 0x1e0);
    FUN_001014c8(g_1cc1d00, 0x3E80, 1, 0, 0, 0, 0x10, 0x10);
    g_1cb0cd0 = g_1cb0c88;
    g_1cb0c98 = g_1cb0c88 + 0x400;
    gfx_resetUiPacketPtr(g_1cb0c88);
    gfx_clearUiQuadQueue();
}
