#include "symbols.h"

/* director_ctrlOpLoop 0x328370, 32 bytes */
/* desc: Control opcode that returns the script to its start and counts the loop. */
int director_ctrlOpLoop(void *a0, unsigned short *a1)
{
    a1[6] |= 0x10;
    return 0x800;
}
