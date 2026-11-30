#include "symbols.h"

/* heap_allocArray 0x1A4DA0, 16 bytes */
/* desc: Allocates count times size bytes with the first-fit allocator. */
int heap_allocArray(int a, int b)
{
    return heap_allocFirstFit64(a * b);
}
