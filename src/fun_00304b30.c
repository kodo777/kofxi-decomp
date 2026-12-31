/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define gfx_drawPolygonStub FUN_0019f3f0_shared_h
#define gfx_queuePolygon FUN_00312b40_shared_h
#include "symbols.h"
#undef gfx_drawPolygonStub
#undef gfx_queuePolygon
#include "camera.h"

typedef struct { float x, y, z; int w; } V4;

extern void gfx_drawPolygonStub(V4 *v, int n, int c);
extern void gfx_queuePolygon(V4 *v, int n);

/* gfx_drawWorldPolygon 0x304B30, 1248 bytes */
/* desc: Copies coloured vertices into camera-relative coordinates, optionally flipping y, and submits them as an untextured
 * polygon. */
void gfx_drawWorldPolygon(V4 *src, int n, int c)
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
        gfx_drawPolygonStub(buf, n, c);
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
