/* NON-MATCHING best attempt: best ~85%: control flow matches; case 0 store scheduling differs (target keeps beqz nop, no delay-slot li 12, lw ee4 early). Tried switch vs if-chain, volatile ed2/ee4/ee8, ed2++ */
#include "symbols.h"
#include "challenge.h"

extern int FUN_003114d0(void);

/* FUN_00357dc0 0x357DC0, 256 bytes */
int FUN_00357dc0(void)
{
    switch (g_challenge.step) {
    case 0:
        (*(int *)&g_challenge.w18) = 12;
        (*(int *)&g_challenge.flags) = (*(int *)&g_challenge.flags) | 0x800 | 0x08000000;
        ((short *)&g_challenge.perSide[0])[g_9e9720] = 56;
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
