#include "symbols.h"

/* file_resetGamePlayBufferPtrs 0x18F3E0, 64 bytes */
/* desc: Zeroes the gameplay buffer pointers and related handles without freeing them. */
void file_resetGamePlayBufferPtrs(void)
{
    g_9bbc00 = 0;
    g_hitReactionTable = 0;
    g_9bb850 = 0;
    g_9bb848 = 0;
    g_9bbbf8 = 0;
    g_9bbbf0 = 0;
}
