#include "symbols.h"

extern short *side_getPointActorByIndex(int idx);
extern long cam_getScrollStepX(short v);

/* cam_getMidpointScrollStepX 0x31FD50, 176 bytes */
/* desc: Computes the X scroll step toward the midpoint between the first two sides' actors. */
long cam_getMidpointScrollStepX(void)
{
    short *a = side_getPointActorByIndex(0);
    short *b = side_getPointActorByIndex(1);
    int d = (int)(math_fabsf((float)(*a - *b)) / 2.0f);
    int r;
    if (*a < *b) {
        r = (short)(*a + d);
    } else {
        r = (short)(*b + d);
    }
    return cam_getScrollStepX(r);
}
