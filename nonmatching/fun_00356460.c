/* NON-MATCHING best attempt: best ~85%: case 0 scheduling differs (target reloads (*(unsigned char *)&g_challenge.step) after the sh stores and puts the sb in the delay slot of the shared return-0 branch; ours hoists the increment); case 1 tail uses beqzl instead of beqz+nop. Tried switch with return/break/default, volatile (*(unsigned char *)&g_challenge.step), local for g_9e9720, if/else chain (worse, block order) */
#include "symbols.h"
#include "challenge.h"
#include "scene.h"

extern int FUN_003114d0(void);

/* FUN_00356460 0x356460, 400 bytes */
int FUN_00356460(void)
{
    int i;
    if ((*(unsigned char *)&g_challenge.step) == 1) {
        i = g_9e9720;
        g_sides[i].i38 = 560;
        g_sides[i].i3c = 224;
        g_sides[i ^ 1].i38 = 560;
        g_sides[i ^ 1].i3c = 224;
        if (g_1d4d918 & 0x80) {
            if (i == FUN_003114d0()) {
                return 1;
            }
            return 2;
        }
        if (g_1d4d918 & 0x40000) {
            return 2;
        }
    } else if ((*(unsigned char *)&g_challenge.step) == 0) {
        (*(int *)&g_challenge.w18) = 13;
        g_challenge.flags = g_challenge.flags | 0x800000 | 0x80000000;
        g_challenge.h3a = 5;
        g_challenge.b44 = 15;
        ((short *)&g_challenge.perSide[0])[g_9e9720 ^ 1] = 37;
        ((short *)&g_challenge.perSide[0])[g_9e9720] = 56;
        (*(unsigned char *)&g_challenge.step) += 1;
    } else {
        return 0;
    }
    return 0;
}
