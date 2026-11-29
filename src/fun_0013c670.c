#include "symbols.h"
extern int FUN_0013e200(int p);
extern void FUN_0016a220(int a, int b, int c, int d);
extern float rand_unitFloat(void);

/* fun_0013c670 0x13C670, 128 bytes */
/* desc: Passes a probability roll and then presses a random direction input. */
int com_tryRandomDirection(int *a)
{
    int r;

    r = FUN_00171ab0(a[55]);
    if (FUN_0013e200(0) == 0) {
        return 0;
    }
    FUN_0016a220(r, (int)(8.0f * rand_unitFloat()) + 2, 0, 1);
    return 1;
}
