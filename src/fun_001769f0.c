#include "symbols.h"
signed char FUN_001769f0(unsigned char c);
char FUN_00176a20(int c);
char FUN_00176a50(int c);
char FUN_00176a80(int c);

/* FUN_001769f0 0x1769F0, 48 bytes */
signed char FUN_001769f0(unsigned char c)
{
    return g_ctype_tbl[c] & 1;
}
/* FUN_00176a20 0x176A20, 48 bytes */
char FUN_00176a20(int c)
{
    return g_ctype_tbl[c & 0xff] & 2;
}
/* FUN_00176a50 0x176A50, 48 bytes */
char FUN_00176a50(int c)
{
    return g_ctype_tbl[c & 0xff] & 4;
}
/* FUN_00176a80 0x176A80, 48 bytes */
char FUN_00176a80(int c)
{
    return g_ctype_tbl[c & 0xff] & 8;
}
