/* NON-MATCHING best attempt: best 95.8%: unrolled loop matches in shape; target uses one more callee-saved reg (s7 as temp/s6 cond, d in a3 not a2, frame 0x100 vs 0xf0). Tried buf[8]/[4], unused 3rd param, local order. FUN_0019f450/3e0 declared unprototyped locally (existing stub units) */
#include "symbols.h"
#include "camera.h"

typedef struct V28 { float x, y, z, w, u; int a, b; } V28;

void FUN_0019f450();
void FUN_0019f3e0();

/* FUN_00303d60 0x303D60, 1328 bytes */
void FUN_00303d60(V28 *src, int n)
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
        FUN_0019f450(buf);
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
        FUN_0019f3e0(buf);
    }
}
