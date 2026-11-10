#include "symbols.h"

extern float FUN_00312900(int a);

/* FUN_0016a750 0x16A750, 352 bytes */
void FUN_0016a750(float *p, float *q, int *ang, float *out)
{
    float dx, dz, dy;
    float sx, cx, sy, cy, sz, cz;
    float t3, t4, t1;
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    dx = q[0] - p[0];
    dy = q[1] - p[1];
    dz = q[2] - p[2];
    sx = FUN_003128d0(ang[0]);
    cx = FUN_00312900(ang[0]);
    sy = FUN_003128d0(ang[1]);
    cy = FUN_00312900(ang[1]);
    sz = FUN_003128d0(ang[2]);
    cz = FUN_00312900(ang[2]);
    t4 = dy * cx - dz * sx;
    t3 = dy * sx + dz * cx;
    t1 = t3 * sy + dx * cy;
    out[0] = t1 * cz - t4 * sz;
    out[1] = t1 * sz + t4 * cz;
    out[2] = t3 * cy - dx * sy;
    out[0] += p[0];
    out[1] += p[1];
    out[2] += p[2];
}
