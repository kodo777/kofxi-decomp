#include "symbols.h"

/* side_getCharaId 0x18A130, 48 bytes */
/* desc: Returns the side's byte 0x04, the character number used to pick music. */
unsigned char side_getCharaId(int i)
{
    return g_sides[i].b04;
}
