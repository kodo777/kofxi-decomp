#include "symbols.h"

/* FUN_00176a50 0x176A50, 48 bytes */
char FUN_00176a50(int c)
{
    return g_ctype_tbl[c & 0xff] & 4;
}
