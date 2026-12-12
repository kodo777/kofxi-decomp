/* NON-MATCHING best attempt: best 95.3%: plain if (g_1ddea78 == 2) {w=z; for...} else {w=z; for...} with function-scope i,w (switch dropped). D rule now fully satisfied: bnel to else with andi s0 MOVED into the likely slot (else head has one predecessor), fall-through re-does andi, both b;nop and the else-path dead nop at 0x34060c match, size 424 = target. Remaining diff is NOT layout: only the w=z copy (move sN,a3) placement/numbering: ours puts it before blez (outside guard, then s4/s1), target puts it last in the loop preheader after move y / andi a (s1 in ==2, s2 in else), which shifts every s-reg by one. Tried: (a) explicit i=0; if (i<n) { w=z; do..while } guard: 94.9%, copy moves into preheader but FIRST (before move y), s-regs still shifted; (b) w=z as first statement inside the do body: worse, z hoisted to entry. Next: permuter (pure register allocation), or w=z placed after something that forces y/a copies first */
#include "symbols.h"

extern void gfx_drawUiPart(void *, int, int);

/* FUN_003404d0 0x3404D0, 432 bytes */
void FUN_003404d0(unsigned char a, unsigned char n, int y, int z)
{
    int i;
    int w;

    if (g_1ddea78 == 2) {
        w = z;
        for (i = 0; i < n; i++) {
            if (i == a)
                gfx_drawUiPart(g_3d3830 + g_3d3e98[i] * 12, y + i * 32 - 32, w);
            else
                gfx_drawUiPart(g_3d3830 + g_3d3ea0[i] * 12, y + i * 32 - 32, w);
        }
    } else {
        w = z;
        for (i = 0; i < n; i++) {
            if (i == a)
                gfx_drawUiPart(g_3d3830 + g_3d3e98[i] * 12, y + i * 32, w);
            else
                gfx_drawUiPart(g_3d3830 + g_3d3ea0[i] * 12, y + i * 32, w);
        }
    }
}
