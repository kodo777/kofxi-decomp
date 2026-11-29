/* NON-MATCHING best attempt: best 98.8%: only register numbering differs (target uses t0-t2 in the g_1d11500 branch, skipping a2; ours a3-a5). Tried: indexed src[i], src++ pointer (best), unused 3rd param (forwarded to callees: 98.9% but a2 shift in else branch), hoisted float locals (89.6%) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define FUN_0019f3f0 FUN_0019f3f0_shared_h
#define gfx_queuePolygon FUN_00312b40_shared_h
#include "symbols.h"
#undef FUN_0019f3f0
#undef gfx_queuePolygon
#include "camera.h"

typedef struct { float x, y, z; int w; } V4;

extern void FUN_0019f3f0(V4 *v, int n);
extern void gfx_queuePolygon(V4 *v, int n);

/* FUN_00304b30 0x304B30, 1248 bytes */
void FUN_00304b30(V4 *src, int n)
{
    V4 buf[56];
    int i;

    if (g_1d11500) {
        for (i = 0; i < n; i++, src++) {
            buf[i].x = src->x - (float)g_cam.viewLeft;
            buf[i].y = 480.0f - (src->y - (float)g_cam.viewTop);
            buf[i].z = src->z;
            buf[i].w = src->w;
        }
        FUN_0019f3f0(buf, n);
    } else {
        for (i = 0; i < n; i++, src++) {
            buf[i].x = src->x - (float)g_cam.viewLeft;
            buf[i].y = src->y - (float)g_cam.viewTop;
            buf[i].z = src->z;
            buf[i].w = src->w;
        }
        gfx_queuePolygon(buf, n);
    }
}
