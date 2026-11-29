#include "symbols.h"

/* side_setEntryGameOver 0x1A0BE0, 32 bytes */
/* desc: Sets the side's entry state byte to 3, used on drop-out and game over. */
void side_setEntryGameOver(unsigned char idx)
{
    g_9bdab8[idx] = 3;
}
