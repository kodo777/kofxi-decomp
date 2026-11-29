#include "symbols.h"

/* bullet_cmdClearAfterimageFlag 0x144420, 32 bytes */
/* desc: Script command that clears the afterimage flag 0x200 at +0x498. */
int bullet_cmdClearAfterimageFlag(void *a, char *b)
{
    *(int *)(b + 0x498) &= ~0x200;
    return 0;
}
