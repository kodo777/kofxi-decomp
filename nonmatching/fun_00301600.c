/* NON-MATCHING best attempt: best ~97%: only s-register assignment of loop vars differs (target base=s0,p2=s1,o2=s2,p1=s3,o1=s4,i=s5,q1=s6,q2=s7; ours permuted); structure/instructions match with int offsets passed as short, loop bound reloaded from g_1cb0c58. Tried declaration order permutations, long vs int, indexed vs pointer loop */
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
    int off;

    FUN_001014c8(g_1cc2180, 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
    FUN_001014c8(g_1cc1e80, 0x3E80, 1, 0, 0, 0, 0x10, 0x10);
    g_1cb0ce0[0] = (int)D_00E2D880;
    g_1cb0cb0[0] = (int)D_00E2D880 + 0x400;
    g_1cb0c58 = n;
    base = g_1cb0c80;
    {
        int *q2 = g_1cb0cb0 + 1, *q1 = g_1cb0ce0 + 1;
        int o1 = 0x3680;
        char *p1 = g_1cc2180 + 0x60;
        int o2 = 0x3E84;
        char *p2 = g_1cc1e80 + 0x60;
        for (i = 1; i < g_1cb0c58; i++) {
            FUN_001014c8(p1, o1, 4, 0x13, 0, 0, 0x100, 0x200);
            FUN_001014c8(p2, o2, 1, 0, 0, 0, 0x10, 0x10);
            *q1 = base;
            *q2 = base + 0x400;
            o1 += 0x200;
            o2 += 4;
            p1 += 0x60;
            p2 += 0x60;
            q1++;
            q2++;
            base += 0x20400;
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
    FUN_00301ac0(g_1cb0c88);
    FUN_00302020();
}
