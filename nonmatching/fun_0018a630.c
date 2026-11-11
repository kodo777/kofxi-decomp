/* NON-MATCHING best attempt: best 98.8%: control flow/tail now match (explicit early returns, switch case 0 falls to break, single trailing return 0xFF). Only reg alloc in the two 0x248-offset address sums differs: target puts final off in the index reg (a2/a1) and both base+off sums in fresh regs; ours reuses base regs. Tried (u8)a0 vs (a0&0xFF), per-case int off local (no change). Untried: Side* local with this flow, unsigned off, permuter */
#include "symbols.h"
#include "scene.h"

extern int FUN_0018a520(int);

/* FUN_0018a630 0x18A630, 368 bytes */
int FUN_0018a630(int a0, int a1)
{
    if (g_92f35a != 0) {
        return 0xFF;
    }
    if (g_gameMode == 8 && g_9e95c0 == 9) {
        return 0xFF;
    }
    if (FUN_0018a520(a0) < 2) {
        return 0xFF;
    }
    switch ((unsigned char)a1) {
    case 1: {
        int off = (a0 & 0xFF) * 0x248;
        if (!(*(unsigned char *)(((int **)((char *)&g_sides[0].memberPtr[0] + off))[*((unsigned char *)&g_sides[0].b2a + off)][4] + 0x4f0) & 0x80)) {
            return 1;
        }
    }
    case 0: {
        int off = (a0 & 0xFF) * 0x248;
        if (!(*(unsigned char *)(((int **)((char *)&g_sides[0].memberPtr[0] + off))[*((unsigned char *)&g_sides[0].b29 + off)][4] + 0x4f0) & 0x80)) {
            return 0;
        }
        break;
    }
    }
    return 0xFF;
}
