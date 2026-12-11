/* NON-MATCHING attempt. THIS FILE is the 89.0% j-IV version (all registers equal to target, only IV increment scheduling differs); the 99.0% version (register int base; base += 0x20400; setup_one helper) is in git at 76c37945a:nonmatching/fun_00301600.c. Queue best stays 99.0%. 2026-12-11 F-rule retry: the remaining difference broke rule step 1 (creation order). base (a source var, assigned before the loop) is created before the strength-reduced induction temps, so it gets the higher reg (s4). In the target it is the LAST created, i.e. an IV created by loop opt and coloured first into s0. FIX FOR REGISTERS (89.0%, all registers equal to target, s0 base / s4..s1 temps / s5 i / s6,s7): int base, j; base = g_1cb0c80; for (i = 1, j = 0; i < g_1cb0c58; i++, j++) { ...calls...; g_1cb0ce0[i] = base + j * 0x20400; g_1cb0cb0[i] = g_1cb0ce0[i] + 0x400; }. Remaining diff is only scheduling: the s0 += 0x20400 increment (and the g_1cb0c58 reload) is emitted last (after s7) where the target interleaves it after s3 (order s5,s4,s3,s0,s2,s1,s6,s7). Next: keep the j-IV form but change where j++ / the base IV appears (j++ before i++, j as the loop counter with i derived, unsigned j, base + j*0x20400 as the first store in the body). Also tried: base + i*0x20400 with base = g_1cb0c80 - 0x20400 (95.5%, loop body and registers match but the preheader computes g-0x20400+0x20400), base + (i-1)*0x20400 either operand order (85.8), do-while with guard (88.5), base = g_1cb0ce0[i] + 0x20400 (99.0). */
#include "symbols.h"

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
    int base, j;
    base = g_1cb0c80;
    for (i = 1, j = 0; i < g_1cb0c58; i++, j++) {
        FUN_001014c8(g_1cc2180 + i * 0x60, 0x3480 + i * 0x200, 4, 0x13, 0, 0, 0x100, 0x200);
        FUN_001014c8(g_1cc1e80 + i * 0x60, 0x3E80 + i * 4, 1, 0, 0, 0, 0x10, 0x10);
        g_1cb0ce0[i] = base + j * 0x20400;
        g_1cb0cb0[i] = g_1cb0ce0[i] + 0x400;
    }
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
