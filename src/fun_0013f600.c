#include "symbols.h"

extern int com_getScriptWaitFrames(int a);

/* com_updateScriptWait 0x13F600, 128 bytes */
/* desc: Adds the wait operand's frames once and returns whether the wait is still longer than the elapsed count. */
int com_updateScriptWait(int a, char *p)
{
    int f = *(int *)(p + 568);
    if (!(f & 0x1000)) {
        *(int *)(p + 568) = f | 0x1000;
        *(short *)(p + 556) += (short)com_getScriptWaitFrames(a);
    }
    if (*(short *)(p + 556) > *(short *)(p + 552)) {
        return 1;
    }
    *(int *)(p + 568) &= ~0x1000;
    return 0;
}
