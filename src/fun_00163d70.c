#include "symbols.h"

/* file_clearLoadHeap 0x163D70, 16 bytes */
/* desc: zeroes the stored heap pointer at the end of the load task */
void file_clearLoadHeap(void)
{
    g_9b47c0 = 0;
}
