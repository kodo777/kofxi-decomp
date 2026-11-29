#include "symbols.h"

/* obj_animIsLastFrameDone 0x32A740, 16 bytes */
/* desc: Tests the animation state flag set when the final frame's duration has elapsed. */
int obj_animIsLastFrameDone(unsigned short *p)
{
    return (p[6] & 0x80) != 0;
}
