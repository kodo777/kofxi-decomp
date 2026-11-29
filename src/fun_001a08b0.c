#include "symbols.h"

/* side_setOtherEntryPrompt 0x1A08B0, 80 bytes */
/* desc: when both sides were playing, sets the prompt flag of the side other than the given one */
void side_setOtherEntryPrompt(unsigned char slot)
{
    if ((g_9bdb00 & 3) == 3) {
        g_9bdaf0 |= g_9bdb00 & (unsigned char)~(1 << slot);
    }
}
