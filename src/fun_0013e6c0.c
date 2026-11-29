#include "symbols.h"

int side_countRemainingMembers(unsigned char side);

/* FUN_0013e6c0 0x13E6C0, 48 bytes */
unsigned char FUN_0013e6c0(int side)
{
    return 3 - side_countRemainingMembers(side);
}
