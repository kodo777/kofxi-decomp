#include "symbols.h"

extern void FUN_0014af50(void);
extern void FUN_0014b2f0(unsigned char a, int b, unsigned char c);

/* FUN_0014b240 0x14B240, 176 bytes */
void FUN_0014b240(void)
{
    FUN_0014af50();
    FUN_0014b2f0(g_sides[0].member[0].m01, 0, g_sides[0].member[0].m10);
    FUN_0014b2f0(g_sides[0].member[1].m01, 1, g_sides[0].member[1].m10);
    FUN_0014b2f0(g_sides[0].member[2].m01, 2, g_sides[0].member[2].m10);
    FUN_0014b2f0(g_sides[1].member[0].m01, 3, g_sides[1].member[0].m10);
    FUN_0014b2f0(g_sides[1].member[1].m01, 4, g_sides[1].member[1].m10);
    FUN_0014b2f0(g_sides[1].member[2].m01, 5, g_sides[1].member[2].m10);
}
