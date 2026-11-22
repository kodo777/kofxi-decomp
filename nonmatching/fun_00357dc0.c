/* NON-MATCHING best attempt: best 85.0%: reading flags into a local before the w18=12 store (u32 f = flags; w18 = 12; flags = f|0x800|0x8000000) fixes the branch layout (beqz+nop, same 244-byte size, as target); left: case 0 register allocation/scheduling only (target a0=12 a3=flags a1=lui 0x800 hoisted, lbu g_9e9720 between or and sw flags; ours v1/a0, lui 0x800 late). Tried f|=0x800 split, perSide member vs short* view (no change). Next: permuter on case 0, or idx local / statement order of perSide store */
#include "symbols.h"
#include "challenge.h"

extern int FUN_003114d0(void);

/* FUN_00357dc0 0x357DC0, 256 bytes */
int FUN_00357dc0(void)
{
    switch (g_challenge.step) {
    case 0:
        {
            unsigned int f = g_challenge.flags;
            g_challenge.w18 = 12;
            f |= 0x800;
            g_challenge.flags = f | 0x08000000;
        }
        g_challenge.perSide[g_9e9720] = 56;
        g_challenge.step++;
        break;
    case 1:
        if (g_1d4d918 & 0x80) {
            if (g_9e9720 == FUN_003114d0()) {
                (*(short *)&g_challenge.h32) = 0x400;
                return 1;
            }
            return 2;
        }
        if (g_1d4d918 & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}
