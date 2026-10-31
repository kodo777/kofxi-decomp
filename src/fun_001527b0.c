#include "symbols.h"

/* FUN_001527b0 0x1527B0, 96 bytes */
void FUN_001527b0(int a)
{
    switch (a) {
    case 1:
        g_92f348 &= ~2;
        break;
    case 0:
        g_92f348 |= 2;
        break;
    }
    g_92f348 |= 1;
}
