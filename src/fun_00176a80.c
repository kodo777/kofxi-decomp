#include "symbols.h"

/* FUN_00176a80 0x176A80, 48 bytes */
char FUN_00176a80(int c)
{
    return g_ctype_tbl[c & 0xff] & 8;
}
