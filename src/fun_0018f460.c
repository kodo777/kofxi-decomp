#include "symbols.h"

/* file_clearLoadBuffers 0x18F460, 80 bytes */
/* desc: Zeroes the 32 load buffer pointers. */
int file_clearLoadBuffers(void)
{
    int i;
    for (i = 0; i < 32; i++) {
        g_9bbb70[i] = 0;
    }
    return 0;
}
