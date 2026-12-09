#include "symbols.h"
#include "buttons.h"

extern int side_getPointActor(int p);
extern int com_rollDecision(int p);
extern void pad_feedSlotCommand(int a, int b, int c, int d);

/* fun_0013c790 0x13C790, 112 bytes */
/* desc: Passes probability entry 4 and inputs direction code 4 with two buttons. */
int com_tryRecoveryRollDir4(int *a)
{
    int r;
    if (side_getPointActor(a[55]) == 0) {
        return 0;
    }
    r = actor_getPadSlot(a[55]);
    if (com_rollDecision(4) == 0) {
        return 0;
    }
    pad_feedSlotCommand(r, 4, BTN_AB, 1);
    return 1;
}
