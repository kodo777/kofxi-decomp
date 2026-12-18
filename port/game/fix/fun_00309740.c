/* port: stage_scaleMatrixAxes (0x309740), VU0 macro mode: vmulx.x / vmuly.y / vmulz.z on the first three rows, so only
   m[0], m[5] and m[10] change. VU float rounding and clamping differ from IEEE in edge cases (docs/FLOAT-AUDIT.md); fnstat. */
#include "symbols.h"
void stage_scaleMatrixAxes(float *m, float *v)
{
    m[0] *= v[0];
    m[5] *= v[1];
    m[10] *= v[2];
}
