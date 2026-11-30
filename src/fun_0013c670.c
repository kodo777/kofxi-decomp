#include "symbols.h"
extern int com_rollDecision(int p);
extern void pad_feedSlotCommand(int a, int b, int c, int d);
extern float rand_unitFloat(void);

/* fun_0013c670 0x13C670, 128 bytes */
/* desc: Passes a probability roll and then presses a random direction input. */
int com_tryRandomDirection(int *a)
{
    int r;

    r = actor_getPadSlot(a[55]);
    if (com_rollDecision(0) == 0) {
        return 0;
    }
    pad_feedSlotCommand(r, (int)(8.0f * rand_unitFloat()) + 2, 0, 1);
    return 1;
}
