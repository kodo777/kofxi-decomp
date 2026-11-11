/* NON-MATCHING best attempt: best ~85%: case 0 scheduling differs (target reloads g_1dfbed2 after the sh stores and puts the sb in the delay slot of the shared return-0 branch; ours hoists the increment); case 1 tail uses beqzl instead of beqz+nop. Tried switch with return/break/default, volatile g_1dfbed2, local for g_9e9720, if/else chain (worse, block order) */
#include "symbols.h"
#include "scene.h"

extern unsigned char g_1dfbed2;
extern unsigned int g_1dfbee4;
extern int g_1dfbee8;
extern short g_1dfbf0a;
extern short g_1dfbf0c[];
extern unsigned char g_1dfbf14;
extern int FUN_003114d0(void);

/* FUN_00356460 0x356460, 400 bytes */
int FUN_00356460(void)
{
    int i;
    if (g_1dfbed2 == 1) {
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
    } else if (g_1dfbed2 == 0) {
        g_1dfbee8 = 13;
        g_1dfbee4 = g_1dfbee4 | 0x800000 | 0x80000000;
        g_1dfbf0a = 5;
        g_1dfbf14 = 15;
        g_1dfbf0c[g_9e9720 ^ 1] = 37;
        g_1dfbf0c[g_9e9720] = 56;
        g_1dfbed2 += 1;
    } else {
        return 0;
    }
    return 0;
}
