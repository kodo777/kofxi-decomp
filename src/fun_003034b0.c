/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9e9790 g_9e9790_shared_h
#define g_9e9794 g_9e9794_shared_h
#define g_9e9798 g_9e9798_shared_h
#include "symbols.h"
#undef g_9e9790
#undef g_9e9794
#undef g_9e9798

extern float g_9e9790;
extern float g_9e9794;
extern float g_9e9798;
void cam_getViewOffsetAndScale(float *, float *, float *);

#ifdef __MWERKS__
/* dead-stripped stand-in: the original file compiled double code before this function, which changes its register allocation;
 * the linker dropped it as unreferenced (scripts/dstrip.py, docs/TOOLS.md "Dead-stripped functions") */
static int dstrip_isNegative(double x)
{
    return x < 0;
}
#endif

/* cam_getViewOffsetAndScale 0x3034B0, 336 bytes */
/* desc: Returns the eye position's x and y offsets from fixed home values and a scale from its z distance; the stage quad drawers
 * widen their quads when the scale is below 1. */
void cam_getViewOffsetAndScale(float *a, float *b, float *c)
{
    float f;
    *a = g_9e9790 + 7.93951;
    *b = g_9e9794 + 139.915;
    f = g_9e9798 + 1653.922;
    *c = ((f * 0.15) / 182.0) + 1.0;
}
