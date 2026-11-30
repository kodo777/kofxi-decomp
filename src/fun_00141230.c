#include "symbols.h"

/* com_checkTimedOpDone 0x141230, 80 bytes */
/* desc: Script op completion check that finishes when flag 0x400 or 0x800 is set or the op timer reaches zero. */
int com_checkTimedOpDone(int a0, int a1, char *p)
{
    int f = *(int *)(p + 568);
    if ((f & 0x400) || (f & 0x800)) {
        *(int *)(p + 532) = 1;
        return 2;
    }
    if (*(short *)(p + 524) == 0) {
        *(int *)(p + 532) = 1;
        return 2;
    }
    return 0;
}
