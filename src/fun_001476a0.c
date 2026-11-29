#include "symbols.h"

extern int FUN_00162030(int);

/* bullet_cmdStopAfterimage 0x1476A0, 32 bytes */
/* desc: Script command that sets the stop bit in the AFT afterimage work. */
int bullet_cmdStopAfterimage(int a0, char *a1)
{
    FUN_00162030(*(int *)(a1 + 0xdc));
    return 0;
}
