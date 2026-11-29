#include "symbols.h"

int side_countRemainingMembers(unsigned char side);

/* com_getLostMemberCount 0x13E6C0, 48 bytes */
/* desc: Returns three minus the side's remaining member count. */
unsigned char com_getLostMemberCount(int side)
{
    return 3 - side_countRemainingMembers(side);
}
