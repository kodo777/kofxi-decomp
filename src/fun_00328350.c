#include "symbols.h"

/* director_ctrlOpHold 0x328350, 32 bytes */
/* desc: Control opcode that stays on this instruction and marks the slot finished. */
int director_ctrlOpHold(void *a0, unsigned short *a1)
{
    a1[6] |= 0x10;
    return 0x1000;
}
