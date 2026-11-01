#include "symbols.h"

extern void FUN_0020e6f0(int a, char *b, int c);

/* FUN_0020e800 0x20E800, 32 bytes */
void FUN_0020e800(int idx, int a, char *base, int b)
{
    FUN_0020e6f0(a, base + idx * 16, b);
}
