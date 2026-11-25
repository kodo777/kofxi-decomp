#include "symbols.h"

/* FUN_0014d9e0 0x14D9E0, 96 bytes */
unsigned FUN_0014d9e0(unsigned a, unsigned char c)
{
    c = 42;
    switch ((unsigned char)a) {
    case 2: break;
    case 3: c += 1; break;
    case 4: c += 2; break;
    default: break;
    }
    return (a & ~0xFFF) | (c | 0x200);
}
