#include "symbols.h"

/* stage_stopAnimEntry 0x30D3D0, 32 bytes */
/* desc: Sets the animation-stopped flag on a single entry of the kind-3 target type. */
void stage_stopAnimEntry(int a0, int *p)
{
    p[3] |= 0x10000000;
}
