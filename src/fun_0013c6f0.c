#include "symbols.h"
extern void FUN_0016a6b0(int *p);

extern int side_getPointActor(int p);
extern int com_rollDecision(int p);

/* fun_0013c6f0 0x13C6F0, 96 bytes */
/* desc: When the point actor exists and a roll with argument 6 succeeds, runs FUN_0016a6b0 to feed a pad command for the computer
 * in a special partner state and returns 1. */
int com_trySpecialStateCommand(int *a)
{
    if (side_getPointActor(a[55]) == 0) {
        return 0;
    }
    if (com_rollDecision(6) == 0) {
        return 0;
    }
    FUN_0016a6b0(a);
    return 1;
}
