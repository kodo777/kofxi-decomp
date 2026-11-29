#include "symbols.h"

int file_loadDataFile(char *path, int base, int off);

/* FUN_0032cf10 0x32CF10, 128 bytes */
int FUN_0032cf10(char *path, int size)
{
    int p = heap_allocFirstFit64(size);
    if (p == 0) {
        *(int *)1 = 1;
    }
    FUN_001a4f20(p, file_loadDataFile(path, p, size));
    return p;
}
