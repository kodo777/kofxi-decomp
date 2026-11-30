#include "symbols.h"

/* file_freeResGroup 0x18F2B0, 304 bytes */
/* desc: Frees the four resource blocks of the selected group and releases the slots. */
void file_freeResGroup(unsigned short a)
{
    switch (a) {
    case 0:
        heap_freeAndClear(&g_9bbc10[2][0]);
        heap_freeAndClear(&g_9bbc10[2][1]);
        heap_freeAndClear(&g_9bbc10[2][2]);
        heap_freeAndClear(&g_9bbc10[2][3]);
        break;
    case 1:
        heap_freeAndClear(&g_9bbc10[1][0]);
        heap_freeAndClear(&g_9bbc10[1][1]);
        heap_freeAndClear(&g_9bbc10[1][2]);
        heap_freeAndClear(&g_9bbc10[1][3]);
        break;
    case 2:
        heap_freeAndClear(&g_9bbc10[0][0]);
        heap_freeAndClear(&g_9bbc10[0][1]);
        heap_freeAndClear(&g_9bbc10[0][2]);
        heap_freeAndClear(&g_9bbc10[0][3]);
        break;
    case 3:
        heap_freeAndClear(&g_9bbc10[0][0]);
        heap_freeAndClear(&g_9bbc10[0][1]);
        heap_freeAndClear(&g_9bbc10[0][2]);
        heap_freeAndClear(&g_9bbc10[0][3]);
        break;
    }
    slots32_release();
}
