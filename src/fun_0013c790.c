#include "symbols.h"

extern int FUN_0018a010(int p);
extern int FUN_0013e200(int p);
extern void FUN_0016a220(int a, int b, int c, int d);

/* fun_0013c790 0x13C790, 112 bytes */
/* desc: Passes probability entry 4 and inputs direction code 4 with two buttons. */
int com_tryRecoveryRollDir4(int *a)
{
    int r;
    if (FUN_0018a010(a[55]) == 0) {
        return 0;
    }
    r = FUN_00171ab0(a[55]);
    if (FUN_0013e200(4) == 0) {
        return 0;
    }
    FUN_0016a220(r, 4, 0x300, 1);
    return 1;
}
