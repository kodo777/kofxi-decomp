#include "symbols.h"

/* side_getGaugeValue 0x18CC20, 48 bytes */
/* desc: Returns the low halfword of the side's i38 or i3c gauge value. */
short side_getGaugeValue(int a, int b)
{
    /* the low half of i38 (b = 0) or i3c (b = 1); a byte-stride base keeps CW from folding +0x38 into the lh */
    return *(short *)((int *)((char *)&g_sides[0].i38 + a * 0x248) + b);
}
