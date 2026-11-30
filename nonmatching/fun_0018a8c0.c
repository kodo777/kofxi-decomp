/* NON-MATCHING best attempt: best 98.0%: register numbering only (target uses a2/a3/t0 where ours a1/a2/a3; one more temp live in target, extra copy andi t0,v0,0xff). Tried u8/uint/int idx, separate copy var, mask placement, load order */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define side_getShiftMember FUN_0018a630_shared_h
#include "symbols.h"
#undef side_getShiftMember
#include "scene.h"

extern int side_getShiftMember(int a);

/* FUN_0018a8c0 0x18A8C0, 304 bytes */
int FUN_0018a8c0(char *p)
{
    int idx;
    int f;

    if (g_settings.playStyle != 0) return 0xFF;
    if (g_gameMode == 8 && g_9e95c0 == 9) return 0xFF;
    idx = ((unsigned int)(*(int *)(p + 0xDC) & 0xC) >> 2) & 0xFF;
    f = *(int *)(p + 0x49C);
    if (f & 0x1000000) return 0xFF;
    if (f & 0x10000000) return 0xFF;
    if (g_1d4d918 & 0x10100) return 0xFF;
    if ((*((unsigned char *)&g_sides[0].b05 + (idx & 0xFF) * 0x248)) == 1) return 0xFF;
    if (*(int *)(p + 0x490) & 0x2000) return 0xFF;
    if (*(int *)(p + 0x48C) & 0x76000) return 0xFF;
    return side_getShiftMember(idx);
}
