#include "symbols.h"
#include "camera.h"

extern long fptodp(float f);            /* 0x12EFB0 */
extern void gfx_queueCircle(int, long, long, long, long, long, int);

/* desc: Queues a circle for a primitive entry, positioned relative to the camera view. */
void gfx_drawPrimCircle(float *p) {
    float y, x, dx;
    long a, b, c, d;
    x = p[2];
    dx = x - (float)*(volatile short *)&g_cam.viewLeft;
    y = p[3] - (float)*(volatile short *)&g_cam.viewTop;
    a = fptodp(dx);
    b = fptodp(y);
    c = fptodp(p[4]);
    d = fptodp(math_fabsf(x - p[16]) / 2.0f);
    gfx_queueCircle(*(int *)(p + 7), 0x3FF0000000000000L, a, b, c, d, 56);
}
