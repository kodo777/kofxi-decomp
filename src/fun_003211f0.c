#include "symbols.h"

extern void FUN_003215d0(int);
extern void FUN_0014bc30(int);
extern void FUN_0018ea60(int);
extern int FUN_00321410(unsigned char *p, int a);
extern unsigned char *g_1dc03c0[6];
extern unsigned char g_1dc03a0[24];

/* FUN_003211f0 0x3211F0, 176 bytes */
int FUN_003211f0(void)
{
    FUN_003215d0(0x30);
    FUN_0014bc30(2);
    FUN_0018ea60(0x31);
    FUN_00321410(g_1dc03c0[0], g_1dc03a0[0]);
    FUN_00321410(g_1dc03c0[1], g_1dc03a0[4]);
    FUN_00321410(g_1dc03c0[2], g_1dc03a0[8]);
    FUN_00321410(g_1dc03c0[3], g_1dc03a0[12]);
    FUN_00321410(g_1dc03c0[4], g_1dc03a0[16]);
    FUN_00321410(g_1dc03c0[5], g_1dc03a0[20]);
    return 1;
}
