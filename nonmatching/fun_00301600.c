/* NON-MATCHING best attempt: best 98.9%: indexed loop (g_1cc2180+i*0x60, 0x3480+i*0x200 etc., base+=0x20400) matches all instructions; only s-regs differ: target base=s0,i=s5,p2=s1,o2=s2,p1=s3,o1=s4; ours base=s5,i=s4, rest shifted down one. Tried pointer-increment loop (97%), reusing int param as base (worse) */
#include "symbols.h"

extern unsigned int g_1cb0c58;
extern int g_1cb0c88, g_1cb0cd0, g_1cb0c98;
extern int g_1cb0ca0, g_1cb0cd8;
extern char g_1cc1e20[], g_1cc1dc0[], g_1cc1d60[], g_1cc1d00[];
extern char D_00E2D880[];
extern char g_1cc21e0[], g_1cc1ee0[];

/* FUN_00301600 0x301600, 656 bytes */
void FUN_00301600(unsigned char n)
{
    int base;
    unsigned int i;

    FUN_001014c8(g_1cc2180, 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
    FUN_001014c8(g_1cc1e80, 0x3E80, 1, 0, 0, 0, 0x10, 0x10);
    g_1cb0ce0[0] = (int)D_00E2D880;
    g_1cb0cb0[0] = (int)D_00E2D880 + 0x400;
    g_1cb0c58 = n;
    base = g_1cb0c80;
    for (i = 1; i < g_1cb0c58; i++) {
        FUN_001014c8(g_1cc2180 + i * 0x60, 0x3480 + i * 0x200, 4, 0x13, 0, 0, 0x100, 0x200);
        FUN_001014c8(g_1cc1e80 + i * 0x60, 0x3E80 + i * 4, 1, 0, 0, 0, 0x10, 0x10);
        g_1cb0ce0[i] = base;
        g_1cb0cb0[i] = base + 0x400;
        base += 0x20400;
    }
    FUN_001014c8(g_1cc1e20, 0x3480, 10, 0x13, 0, 0, 0x280, 0x1e0);
    FUN_001014c8(g_1cc1dc0, 0x3E80, 1, 0, 0, 0, 0x10, 0x10);
    g_1cb0cd8 = g_1cb0c90;
    g_1cb0ca0 = g_1cb0c90 + 0x400;
    FUN_001014c8(g_1cc1d60, 0x3480, 10, 0x13, 0, 0, 0x280, 0x1e0);
    FUN_001014c8(g_1cc1d00, 0x3E80, 1, 0, 0, 0, 0x10, 0x10);
    g_1cb0cd0 = g_1cb0c88;
    g_1cb0c98 = g_1cb0c88 + 0x400;
    FUN_00301ac0(g_1cb0c88);
    FUN_00302020();
}
