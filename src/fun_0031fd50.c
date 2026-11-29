#include "symbols.h"

extern short *FUN_0018a040(int idx);
extern void cam_getScrollStepX(short v);

/* cam_getMidpointScrollStepX 0x31FD50, 176 bytes */
/* desc: Computes the X scroll step toward the midpoint between the first two sides' actors. */
void cam_getMidpointScrollStepX(void)
{
    short *a = FUN_0018a040(0);
    short *b = FUN_0018a040(1);
    int d = (int)(math_fabsf((float)(*a - *b)) / 2.0f);
    int r;
    if (*a < *b) {
        r = (short)(*a + d);
    } else {
        r = (short)(*b + d);
    }
    cam_getScrollStepX(r);
}
