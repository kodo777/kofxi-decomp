/* NON-MATCHING best attempt: best 93.8%: stack layout, regs, switch, px+= all match; remaining: angle path ay cvt goes to fv1 with its 0xb4/0xec stores delayed past the z stores (target: fv0, stored at once), and non-angle path target does mtc1 a1/a3 straight into ft regs (cvt in place) and converts bx before by. Tried with no change at all (identical code): chained stores v[0][1]=v[2][1]=ay, copy v[2][1]=v[0][1], float temps fay/fby in the else path, writing v through float *p. Also fixed the stale FUN_00323c60 prototype in symbols.h (it had no float z/angle and stopped the seed from compiling). Untried: local declaration order, int vs short for ay/by, hoisting float conversions above if(angle), a struct for the vertices */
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
        float *p = v[0];
        p[0] = ax;
        p[7] = dx;
        p[14] = bx;
        p[21] = cx;
        ctr[0] = cxi;
        ctr[1] = cyi;
        p[1] = ay;
        p[15] = ay;
        p[2] = z;
        p[9] = z;
        p[16] = z;
        p[23] = z;
        ctr[2] = z;
        p[8] = by;
        p[22] = by;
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
        float fay, fby;
        out[0] = ax;
        out[1] = fay = ay;
        out[2] = z;
        out[7] = dx;
        out[8] = fby = by;
        out[9] = z;
        out[14] = bx;
        out[15] = fay;
        out[16] = z;
        out[21] = cx;
        out[22] = fby;
        out[23] = z;
    }
}
