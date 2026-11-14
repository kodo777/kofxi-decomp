#include "symbols.h"
#include "camera.h"

extern long fptodp(float f);                 /* 0x1224C0 */
extern float math_fabsf(float f);            /* 0x12EFB0 */
extern void FUN_00314430(int, long, long, long, long, long, int);

void FUN_00303a30(float *p) {
    float y, x, dx;
    long a, b, c, d;
    x = p[2];
    dx = x - (float)*(volatile short *)&g_cam.viewLeft;
    y = p[3] - (float)*(volatile short *)&g_cam.viewTop;
    a = fptodp(dx);
    b = fptodp(y);
    c = fptodp(p[4]);
    d = fptodp(math_fabsf(x - p[16]) / 2.0f);
    FUN_00314430(*(int *)(p + 7), 0x3FF0000000000000L, a, b, c, d, 56);
}
