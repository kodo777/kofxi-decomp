#include "symbols.h"

/* FUN_001a4da0 0x1A4DA0, 16 bytes */
int FUN_001a4da0(int a, int b)
{
    return heap_allocFirstFit64(a * b);
}
