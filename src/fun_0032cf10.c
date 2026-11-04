#include "symbols.h"

int FUN_001a3f30(char *path, int base, int off);
void FUN_001a4f20(int a, int b);

/* FUN_0032cf10 0x32CF10, 128 bytes */
int FUN_0032cf10(char *path, int size)
{
    int p = heap_allocFirstFit64(size);
    if (p == 0) {
        *(int *)1 = 1;
    }
    FUN_001a4f20(p, FUN_001a3f30(path, p, size));
    return p;
}
