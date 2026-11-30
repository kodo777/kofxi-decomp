#include "symbols.h"

/* actor_checkCmdMotion 0x167220, 64 bytes */
/* desc: Command check that passes the entry's input code and flags to the pad command test. */
void actor_checkCmdMotion(char *a, unsigned short *b)
{
    pad_checkSlotCommand(actor_getPadSlot(*(int *)(a + 0xdc)), b[2], b[7]);
}
