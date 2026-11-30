/* NON-MATCHING best attempt: best 84.8%: parked-tier retry (3 attempts): peephole off alone gives same length, 82.3%; statement/decl order of t0(aa8)/a3(aac) has no effect - CW forward-substitutes single-use t0 into x so aac is computed first and t0 reconverted at once. Adding opt_propagation off fixes that (aa8 first, t0 kept in its own reg, reconverted late like target) but then 2048.0f (lui 0x4500/mtc1) is materialised once and shared instead of twice, 392 vs 404 bytes, 76.3%. Next: peephole off + opt_propagation off with 2048.0f defeated per use (e.g. opt_common_subs off too, or a separate constant per expression) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define scene_GalleryViewerBuildTilePacket FUN_003411b0_shared_h
#include "symbols.h"
#undef scene_GalleryViewerBuildTilePacket

void scene_GalleryViewerBuildTilePacket(int a, int b, int c, int d);

#pragma push
#pragma peephole off
#pragma opt_propagation off
/* FUN_003414a0 0x3414A0, 416 bytes */
void FUN_003414a0(unsigned int a0, unsigned int a1)
{
    int a2 = (int)(128.0f * g_1ddea94);
    int t0, a3, x, y;
    t0 = (int)(2048.0f - (float)(g_1ddeaa8 >> 1) * g_1ddea94);
    a3 = (int)(2048.0f - (float)(g_1ddeaac >> 1) * g_1ddea94);
    x = t0 + (g_1ddea98 + (float)(a0 * a2));
    y = (int)((float)a3 + (g_1ddea9c + (float)(a1 * a2)));
    if (x + a2 < 1024) {
        a2 = 0;
    }
    scene_GalleryViewerBuildTilePacket(x, y, a2, a3);
}
#pragma pop
