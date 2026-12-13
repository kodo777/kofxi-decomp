#include "symbols.h"

extern int actor_tryGuardCancelCommands(char *a);

/* fun_001882f0 0x1882F0, 112 bytes */
/* desc: State check that runs the command and gauge-spending actions of actor_tryGuardCancelCommands and returns the chosen move id. */
short actor_checkGuardCancel(char *a)
{
    unsigned short r;
    if (*(int *)(a + 1180) & 0x08000100) {
        return -1;
    }
    r = actor_tryGuardCancelCommands(a);
    if (r == 0xffff) {
        return -1;
    }
    *(unsigned char *)(a + 246) = 2;
    *(unsigned char *)(a + 1405) = 0;
    return r;
}
