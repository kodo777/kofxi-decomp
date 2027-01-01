#include "symbols.h"

/* practice_clearInputPlayFlags 0x33BA10, 48 bytes */
/* desc: Clears the leading byte of both sides' practice input lists and of both sides' 12-byte records at g_9e8af0, apparently
 * stopping input playback. */
void practice_clearInputPlayFlags(void)
{
    g_9e8b10[0].state = 0;
    g_9e8b10[1].state = 0;
    g_9e8af0[0].state = 0;
    g_9e8af0[1].state = 0;
}
