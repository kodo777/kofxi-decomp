#include "symbols.h"

extern float rand_unitFloat(void);

/* FUN_0013e440 0x13E440, 176 bytes */
int FUN_0013e440(int a)
{
    int r;
    if (a < 30) {
        return a + 1;
    }
    if (a < 36) {
        return (a - 30) * 10 + ((int)(9.0f * rand_unitFloat()) + 1);
    }
    r = (int)(30.0f * rand_unitFloat()) + 1;
    if (a == 36) {
        r += 30;
    }
    return r;
}
