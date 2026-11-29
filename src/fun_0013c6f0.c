#include "symbols.h"
extern void FUN_0016a6b0(int *p);

extern int side_getPointActor(int p);
extern int com_rollDecision(int p);

/* fun_0013c6f0 0x13C6F0, 96 bytes */
int FUN_0013c6f0(int *a)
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
