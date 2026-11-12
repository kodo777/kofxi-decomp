/* NON-MATCHING best attempt: best 98.5%: only register choice of the 0x248 index temps differs (g_sides+3 base in v1 vs a0; target computes xori before me chain); retry also tried direct g_sides[i].field indexing (worse, CSE lost) and side/other int locals (identical to saved) */
#include "symbols.h"
#include "challenge.h"

extern unsigned char *FUN_0018a040(int idx);

/* FUN_00357420 0x357420, 432 bytes */
int FUN_00357420(void)
{
    switch (g_challenge.step) {
    case 0:
        *((volatile unsigned char *)&g_challenge + 0x30) = 1;
        g_challenge.w18 |= 2;
        g_challenge.flags |= 0x01000000;
        g_challenge.perSide[g_9e9720 ^ 1] = 0x59;
        g_challenge.perSide[g_9e9720] = 0x21;
        g_challenge.step += 1;
        break;
    case 1:
        if (FUN_0018a040(g_9e9720 ^ 1)[0x4f0] & 0x80) {
            return 1;
        }
        {
            int side = g_9e9720;
            int other = side ^ 1;
            int me = side * 0x248;
            int o = other * 0x248;
            int m = *((unsigned char *)&g_sides[0].b03 + o);
            if (*((unsigned char *)&g_sides[0].b07 + me) == 0) {
                *(short *)((m << 5) + ((char *)&g_sides[0].member[0].s08 + o)) = 0x59;
            }
            *(int *)((char *)&g_sides[0].i38 + me) = 560;
            *(int *)((char *)&g_sides[0].i3c + me) = 224;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 2;
        }
        break;
    }
    return 0;
}
