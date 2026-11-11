/* NON-MATCHING best attempt: best 95.8%: registers/offset sharing match with &g_sides[0].b29+off form; tail differs: target has bnez/nop/b/move v0,zero/li 255 (if-else single exit) while ours folds into bnezl/beqzl delay slot. Tried switch, goto, ternary, if/else result var, Side* local, off local */
#include "symbols.h"
#include "scene.h"

extern int FUN_0018a520(int);

/* FUN_0018a630 0x18A630, 368 bytes */
int FUN_0018a630(int a0, int a1)
{
    int r = 0xFF;

    if (g_92f35a == 0 && !(g_gameMode == 8 && g_9e95c0 == 9) && FUN_0018a520(a0) >= 2) {
        switch ((unsigned char)a1) {
        case 1:
            if (!(*(unsigned char *)(((int **)((char *)&g_sides[0].memberPtr[0] + (unsigned char)a0 * 0x248))[*((unsigned char *)&g_sides[0].b2a + (unsigned char)a0 * 0x248)][4] + 0x4f0) & 0x80)) {
                return 1;
            }
        case 0:
            if (!(*(unsigned char *)(((int **)((char *)&g_sides[0].memberPtr[0] + (unsigned char)a0 * 0x248))[*((unsigned char *)&g_sides[0].b29 + (unsigned char)a0 * 0x248)][4] + 0x4f0) & 0x80)) {
                r = 0;
            }
        }
    }
    return r;
}
