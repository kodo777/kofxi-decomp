#include "symbols.h"

/* actor_branchCondNever 0x181CD0, 16 bytes */
/* desc: Branch callback that always fails; installed when a branch entry selects no condition. */
int actor_branchCondNever(void)
{
    return 0;
}
