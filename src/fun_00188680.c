#include "symbols.h"

/* desc: Returns -1 when actor flags forbid the run-stop check. */
int actor_isRunStopBlocked(char *p) {
    if (!(*(unsigned int *)(p + 0x490) & 3)) {
        return -((*(unsigned int *)(p + 0x494) & 0x08000400) != 0);
    }
    return -1;
}
