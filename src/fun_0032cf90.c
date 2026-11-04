#include "symbols.h"

void FUN_001a4f20(int a, int b);

/* FUN_0032cf90 0x32CF90, 128 bytes */
int FUN_0032cf90(void *a, int size)
{
    int p = heap_allocFirstFit64(size);
    if (p == 0) {
        *(int *)1 = 1;
    }
    FUN_001a4f20(p, FUN_001a40d0(a, p, size));
    return p;
}
