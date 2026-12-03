#include "symbols.h"

extern char *side_getPointActorByIndex(int idx);
extern void array_setS16(short *arr, int idx, short val);

/* fun_00353ec0 0x353EC0, 96 bytes */
/* desc: On both sides' point actors, sets the low nine bits of flags 0x49c and zeroes the halfword array at 0x28c, called by the
 * challenge update after the clear. */
void challenge_setActorClearFlags(void)
{
    char *p;

    p = side_getPointActorByIndex(0);
    *(int *)(p + 1180) |= 0x1ff;
    array_setS16((short *)(p + 652), 0, 40);
    p = side_getPointActorByIndex(1);
    *(int *)(p + 1180) |= 0x1ff;
    array_setS16((short *)(p + 652), 0, 40);
}
