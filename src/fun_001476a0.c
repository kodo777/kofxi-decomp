#include "symbols.h"

extern int aft_requestStop(int);

/* bullet_cmdStopAfterimage 0x1476A0, 32 bytes */
/* desc: Script command that sets the stop bit in the AFT afterimage work. */
int bullet_cmdStopAfterimage(int a0, char *a1)
{
    aft_requestStop(*(int *)(a1 + 0xdc));
    return 0;
}
