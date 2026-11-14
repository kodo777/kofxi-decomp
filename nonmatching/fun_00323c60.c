/* NON-MATCHING best attempt: best 93.8%: stack layout, regs, switch, px+= all match; remaining: angle path float scheduling (ay cvt once -> fv0 stored to 0xb4/0xec immediately, ours uses fv1 and delays) and non-angle path store order (target cvts a1/a3 into ft regs differently); tried chained stores not yet */
#include "symbols.h"
#include "camera.h"

/* FUN_00323c60 0x323C60, 928 bytes */
void FUN_00323c60(float *out, float z, short x, short y, short w, short h,
                  unsigned short flags, unsigned short mode, int obj,
                  unsigned short angle)
{
    short px = x - w / 2;
    short py = y - h / 2;
    short dx, bx, cx, ax, by, ay;
    int cxi, cyi;
    float ctr[3];
    float pt[3];
    int rot[3];
    float res[4];
    float v[4][7];
    int i;

    switch (mode) {
    case 0:
        break;
    case 1:
        px += g_cam.viewLeft;
        py += g_cam.viewTop;
        break;
    case 2:
        px += FUN_00151af0(obj, 0);
        py += FUN_00151af0(obj, 1);
        break;
    }
    cxi = px + w / 2;
    cyi = py + h / 2;
    if (flags & 1) {
        bx = px;
        ax = px + w;
        dx = ax;
        cx = px;
    } else {
        ax = px;
        bx = px + w;
        dx = px;
        cx = bx;
    }
    if (flags & 2) {
        by = py;
        ay = py + h;
    } else {
        ay = py;
        by = py + h;
    }
    if (angle != 0) {
        v[0][0] = ax;
        v[1][0] = dx;
        v[2][0] = bx;
        v[3][0] = cx;
        ctr[0] = cxi;
        ctr[1] = cyi;
        v[0][1] = ay;
        v[2][1] = ay;
        v[0][2] = z;
        v[1][2] = z;
        v[2][2] = z;
        v[3][2] = z;
        ctr[2] = z;
        v[1][1] = by;
        v[3][1] = by;
        for (i = 0; i < 4; i++) {
            pt[0] = v[i][0];
            pt[1] = v[i][1];
            pt[2] = v[i][2];
            rot[0] = 0;
            rot[1] = 0;
            rot[2] = angle / 100.0f;
            FUN_0016a750(ctr, pt, rot, res);
            out[0] = res[0];
            out[1] = res[1];
            out[2] = z;
            out += 7;
        }
    } else {
        out[0] = ax;
        out[1] = ay;
        out[2] = z;
        out[7] = dx;
        out[8] = by;
        out[9] = z;
        out[14] = bx;
        out[15] = ay;
        out[16] = z;
        out[21] = cx;
        out[22] = by;
        out[23] = z;
    }
}
