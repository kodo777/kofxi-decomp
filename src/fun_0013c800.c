#include "symbols.h"
#include "buttons.h"

extern int side_getPointActor(int p);
extern int com_rollDecision(int p);
extern void pad_feedSlotCommand(int a, int b, int c, int d);

/* fun_0013c800 0x13C800, 112 bytes */
/* desc: Passes probability entry 5 and inputs direction code 8 with two buttons. */
int com_tryRecoveryRollDir8(int *a)
{
    int r;
    if (side_getPointActor(a[55]) == 0) {
        return 0;
    }
    r = actor_getPadSlot(a[55]);
    if (com_rollDecision(5) == 0) {
        return 0;
    }
    pad_feedSlotCommand(r, 8, BTN_AB, 1);
    return 1;
}
