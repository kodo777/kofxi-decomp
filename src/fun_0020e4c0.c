#include "symbols.h"

extern void FUN_0020df80(void *a, void *b);

/* FUN_0020e4c0 0x20E4C0, 32 bytes */
void FUN_0020e4c0(int idx, void *a, char *base)
{
    FUN_0020df80(a, base + idx * 16);
}
