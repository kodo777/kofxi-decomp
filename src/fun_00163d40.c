#include "symbols.h"

/* file_setLoadHeap 0x163D40, 48 bytes */
/* desc: stores g_9bad78, the heap also used for load buffers, and clears the flag */
void file_setLoadHeap(int arg)
{
    g_9b47d0 = 0;
    if (arg == 0) {
        g_9b47c0 = 0;
    } else {
        g_9b47c0 = arg;
    }
}
