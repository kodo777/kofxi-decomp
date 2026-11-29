#include "symbols.h"

extern float rand_unitFloat(void);

/* com_getScriptWaitFrames 0x13E440, 176 bytes */
/* desc: Converts a wait operand into a frame count, randomised for the higher operand values. */
int com_getScriptWaitFrames(int a)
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
