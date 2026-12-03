#include "symbols.h"
#include "camera.h"

typedef struct V28 { float x, y, z, w, u; int a, b; } V28;

void gfx_submitWorldVertsFlippedStub();
void gfx_submitWorldVertsStub();

/* gfx_drawWorldVerts 0x303D60, 1328 bytes */
/* desc: Copies vertices into camera-relative coordinates, optionally flipping y, and submits them for drawing. */
void gfx_drawWorldVerts(V28 *src, int n, int tex)
{
    int i;
    V28 *d;
    V28 buf[4];
    d = buf;
    if (g_1d11500 != 0) {
        for (i = 0; i < n; i++) {
            d->x = src->x - g_cam.viewLeft;
            d->y = 480.0f - (src->y - g_cam.viewTop);
            d->z = src->z;
            d->w = src->w;
            d->u = src->u;
            d->a = src->a;
            d->b = src->b;
            src++;
            d++;
        }
        gfx_submitWorldVertsFlippedStub(buf, n, tex);
    } else {
        for (i = 0; i < n; i++) {
            d->x = src->x - g_cam.viewLeft;
            d->y = src->y - g_cam.viewTop;
            d->z = src->z;
            d->w = src->w;
            d->u = src->u;
            d->a = src->a;
            d->b = src->b;
            src++;
            d++;
        }
        gfx_submitWorldVertsStub(buf, n, tex);
    }
}
