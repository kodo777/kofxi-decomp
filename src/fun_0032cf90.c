#include "symbols.h"

/* file_loadCompressedToNewBlock 0x32CF90, 128 bytes */
/* desc: Allocates a heap block, loads compressed data into it and shrinks the block to the loaded size. */
int file_loadCompressedToNewBlock(void *a, int size)
{
    int p = heap_allocFirstFit64(size);
    if (p == 0) {
        *(int *)1 = 1;
    }
    heap_resizeBlock(p, file_loadCompressedDataSync(a, p, size));
    return p;
}
