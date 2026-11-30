#include "symbols.h"

/* pad_toDirBitInput 0x168280, 96 bytes */
/* desc: Keeps the button bits of an input word and converts its direction nibble to a single-bit direction code. */
unsigned short pad_toDirBitInput(unsigned short a0)
{
    short tbl[16] = { 0, 1, 2, 0, 4, 0x10, 0x40, 0, 8, 0x20, 0x80, 0, 0, 0, 0, 0 };
    return (a0 & 0x3f00) | ((unsigned char *)tbl)[(a0 & 0xf) * 2];
}
