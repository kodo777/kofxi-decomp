#include "symbols.h"

/* side_setEntryContinue 0x1A0BC0, 32 bytes */
/* desc: Sets the side's entry state byte to 2, used when going to the Continue scene. */
void side_setEntryContinue(unsigned char slot)
{
    g_9bdab8[slot] = 2;
}
