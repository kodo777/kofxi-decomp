#include "symbols.h"

/* math_rotatePointAroundPivot 0x16A750, 352 bytes */
/* desc: Rotates a 3D point around a pivot by three Euler angles in degrees. */
void math_rotatePointAroundPivot(float *p, float *q, int *ang, float *out)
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
    sx = math_sinDeg(ang[0]);
    cx = math_cosDeg(ang[0]);
    sy = math_sinDeg(ang[1]);
    cy = math_cosDeg(ang[1]);
    sz = math_sinDeg(ang[2]);
    cz = math_cosDeg(ang[2]);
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
