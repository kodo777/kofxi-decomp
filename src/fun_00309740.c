#include "symbols.h"

/* 0x309740, 48 bytes: scale diagonal of a 3x4 matrix by a vector (VU0 macro inline asm) */
/* desc: Scales the first three rows of a matrix by the x, y and z of a vector using VU0. */
void stage_scaleMatrixAxes(float *m, float *v)
{
    __asm__ __volatile__(
        "lqc2 $vf15,0x0(%1)\n"
        "lqc2 $vf6,0x0(%0)\n"
        "lqc2 $vf7,0x10(%0)\n"
        "lqc2 $vf8,0x20(%0)\n"
        "vmulx.x $vf6,$vf6,$vf15\n"
        "vmuly.y $vf7,$vf7,$vf15\n"
        "vmulz.z $vf8,$vf8,$vf15\n"
        "sqc2 $vf6,0x0(%0)\n"
        "sqc2 $vf7,0x10(%0)\n"
        "sqc2 $vf8,0x20(%0)\n"
        : : "r"(m), "r"(v) : "memory");
}
