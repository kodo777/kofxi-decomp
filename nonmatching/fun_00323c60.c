/* NON-MATCHING best attempt: best 93.8%: (parked phase 2) optsweep hint opt_dead_code off REJECTED: it drops the attempt to 75.7% (frame grows to 0x160 with s7/s8 but locals/regs shift, many diffs), so the 93.8% seed stays without pragmas. Also no change at all (identical code): moving p[8]/p[22]=by before the z stores in the angle path, and plain out[1]=ay/out[15]=ay (no float temps) in the else path. Remaining diffs unchanged: angle-path ay cvt into fv1 with 0xb4/0xec stores delayed (target fv0, stored at once); else-path target mtc1 a1/a3 straight into f3/f2 (cvt in place) and converts bx before by. Statement order inside either branch seems irrelevant (scheduler output identical); untried: int vs short for ay/by, local declaration order, struct for vertices, other pragmas (opt_propagation off, scheduling) */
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
