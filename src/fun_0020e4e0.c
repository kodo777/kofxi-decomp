#include "symbols.h"

extern void FUN_0020e050(int a, char *b, int c, int d);

/* FUN_0020e4e0 0x20E4E0, 32 bytes */
void FUN_0020e4e0(int idx, int a, int b, int c, char *base)
{
    FUN_0020e050(c, base + idx * 16, a, b);
}
