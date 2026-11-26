/* NON-MATCHING best attempt: best 91.9%: #pragma opt_propagation off (push/pop) around the saved attempt lifts 85.0% -> 91.9% (case 0 only left: target a0=12, a3=flags, a1=lui 0x800, ori into fresh a0, w18 store before ori; ours v1=12, ori a1,a1 in place, w18 store after ori). With the pragma: one-statement flags|0x800|0x8000000 worse (more diffs); f|=0x800; f|=0x8000000; flags=f same 91.9%. Next: permuter from the pragma version on case 0 */
#include "symbols.h"
#include "challenge.h"

extern int FUN_003114d0(void);

/* FUN_00357dc0 0x357DC0, 256 bytes */
#pragma push
#pragma opt_propagation off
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
#pragma pop
