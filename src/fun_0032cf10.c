#include "symbols.h"

int file_loadDataFile(char *path, int base, int off);

/* file_loadFileToNewBlock 0x32CF10, 128 bytes */
/* desc: Allocates a heap block, loads a file into it and shrinks the block to the loaded size. */
int file_loadFileToNewBlock(char *path, int size)
{
    int p = heap_allocFirstFit64(size);
    if (p == 0) {
        *(int *)1 = 1;
    }
    heap_resizeBlock(p, file_loadDataFile(path, p, size));
    return p;
}
