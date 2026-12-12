/* NON-MATCHING best attempt: best 93.8%: (parked phase 2026-12-11) group D rule does not apply: no delay-slot/branch-likely difference remains (the only branch diffs are offset shifts from the extra 3 words); the miss is FPU register allocation/scheduling of the y conversions. Target converts ay/by in place (else path: mtc1 a1,f3; cvt f3,f3 and mtc1 a3,f2; cvt f2,f2; angle path ay cvt f0,f0 stored to 0xb4/0xec at once), ours goes through f0 (cvt f2,f0 / cvt f1,f0) with the stores delayed and two extra nops. Tried this phase: chained p[1]=p[15]=ay / out[1]=out[15]=ay (92.8%, worse), struct {x,y,z,pad[4]} vertices with v[i].y stores (identical code, 93.8%), int ay/by with (short) casts (90.4%, GPR part breaks, FPU part unchanged). Untried: local declaration order, opt_propagation off / scheduling pragmas, computing the y floats before the angle test */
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
        px += stage_getParallaxScroll(obj, 0);
        py += stage_getParallaxScroll(obj, 1);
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
        p[8] = by;
        p[22] = by;
        p[2] = z;
        p[9] = z;
        p[16] = z;
        p[23] = z;
        ctr[2] = z;
        for (i = 0; i < 4; i++) {
            pt[0] = v[i][0];
            pt[1] = v[i][1];
            pt[2] = v[i][2];
            rot[0] = 0;
            rot[1] = 0;
            rot[2] = angle / 100.0f;
            math_rotatePointAroundPivot(ctr, pt, rot, res);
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
