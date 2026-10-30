#include "symbols.h"

/* FUN_00176a20 0x176A20, 48 bytes */
char FUN_00176a20(int c)
{
    return g_ctype_tbl[c & 0xff] & 2;
}
