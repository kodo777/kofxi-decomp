#include "symbols.h"

extern void com_checkActorStateCond(int a, char *p);

/* com_checkStateWaitOpDone 0x141830, 128 bytes */
/* desc: Script op completion check that tests an actor state condition and keeps the op going until the condition is recorded as
 * met. */
int com_checkStateWaitOpDone(int x, int a, char *p)
{
    int f = *(int *)(p + 1168);
    if (!(f & 2) && !(f & 0x2000)) {
        return 2;
    }
    if (*(int *)(p + 544) == 0) {
        com_checkActorStateCond(a, p);
        *(int *)(p + 532) = 1;
    }
    if (*(int *)(p + 568) & 0x100) {
        return 2;
    }
    return 0;
}
