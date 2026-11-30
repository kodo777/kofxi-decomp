#include "symbols.h"

/* pad_clearAllUnflaggedHoldTimes 0x1726B0, 64 bytes */
/* desc: Per-frame loop over the eight input slots that clears the button hold counters not flagged to be kept. */
void pad_clearAllUnflaggedHoldTimes(void)
{
    int i = 0;
    do {
        pad_clearUnflaggedHoldTimes(i);
        i++;
    } while (i < 8);
}
