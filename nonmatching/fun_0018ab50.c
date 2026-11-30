/* NON-MATCHING best attempt: best 95.9%: only register numbering differs (target keeps 0xdc-masked temp in a2, idx in v0, 0x49c test in v1; ours a1/v1/v0). Tried unsigned char idx, separate x local, unused a1 param, 1-arg callee proto, &0xff placement. */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define side_getShiftMember FUN_0018a630_shared_h
#include "symbols.h"
#undef side_getShiftMember
#include "scene.h"

extern int side_getShiftMember(int);

/* FUN_0018ab50 0x18AB50, 304 bytes */
int FUN_0018ab50(char *a0, int a1)
{
    unsigned char idx;
    unsigned x;

    if (g_settings.playStyle != 0) {
        return 0xFF;
    }
    if (g_gameMode == 8 && g_9e95c0 == 9) {
        return 0xFF;
    }
    x = *(unsigned *)(a0 + 0xdc) & 0xc;
    idx = x >> 2;
    if (*(int *)(a0 + 0x49c) & 0x800000) {
        return 0xFF;
    }
    if (g_1d4d918 & 0x10100) {
        return 0xFF;
    }
    if ((*((unsigned char *)&g_sides[0].b05 + (idx & 0xff) * 0x248)) == 1) {
        return 0xFF;
    }
    if (*(int *)(a0 + 0x490) & 0x2000) {
        return 0xFF;
    }
    if (*(int *)(a0 + 0x48c) & 0x76000) {
        return 0xFF;
    }
    if (*(int *)(a0 + 0x4a0) & 0x1f) {
        return 0xFF;
    }
    return side_getShiftMember(idx);
}
