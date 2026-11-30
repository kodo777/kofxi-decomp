#include "symbols.h"

/* result_hasClearVariant 0x1769F0, 48 bytes */
/* desc: Tests bit 0 of a character's flag byte, which makes the clear-demo load pick a variant. */
signed char result_hasClearVariant(unsigned char c)
{
    return g_ctype_tbl[c] & 1;
}
/* result_hasClearResGroup 0x176A20, 48 bytes */
/* desc: Tests bit 1 of a character's flag byte, which makes the clear demo use and later free resource group 3. */
char result_hasClearResGroup(int c)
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
