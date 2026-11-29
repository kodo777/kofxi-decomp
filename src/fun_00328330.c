#include "symbols.h"

/* director_ctrlOpEnd 0x328330, 32 bytes */
/* desc: Control opcode that flags the script task to end. */
int director_ctrlOpEnd(void *a0, unsigned short *a1)
{
    a1[6] |= 0x10;
    return 0x200;
}
