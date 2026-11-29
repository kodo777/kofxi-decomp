#include "symbols.h"

extern unsigned char tbl_3dc870[];

/* com_getMoveRangeLimit 0x13E6A0, 32 bytes */
/* desc: Returns the range-band limit table entry for a move id. */
unsigned char com_getMoveRangeLimit(int a)
{
    return tbl_3dc870[a & 0xff];
}
