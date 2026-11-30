#include "symbols.h"

/* director_clearControlSlot 0x322B00, 64 bytes */
/* desc: Zeroes a 20-byte director control slot and sets its halfword at offset 16 to 0xffff. */
void director_clearControlSlot(void *p)
{
    mem_setBytes(p, 0, 20);
    *(unsigned short *)((char *)p + 16) = 0xffff;
}
