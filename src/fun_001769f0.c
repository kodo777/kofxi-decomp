#include "symbols.h"

/* result_hasClearVariant 0x1769F0, 48 bytes */
/* desc: Tests bit 0 of a character's flag byte, which makes the clear-demo load pick a variant. */
signed char result_hasClearVariant(unsigned char c)
{
    return g_ctype_tbl[c] & 1;
}
/* result_hasClearResGroup 0x176A20, 48 bytes */
/* desc: Tests bit 1 of a character's flag byte, which makes the clear demo use and later free resource group 3. */
char result_hasClearResGroup(unsigned char c)
{
    return g_ctype_tbl[c] & 2;
}
/* result_hasClearResSecondKey 0x176A50, 48 bytes */
/* desc: Tests flag bit 2 of a character, which makes the clear resource lookup also match the second key. */
char result_hasClearResSecondKey(int c)
{
    return g_ctype_tbl[c & 0xff] & 4;
}
/* result_usesClearMesData 0x176A80, 48 bytes */
/* desc: Tests flag bit 3 of a character, which makes the clear demo release message data when it unloads. */
char result_usesClearMesData(int c)
{
    return g_ctype_tbl[c & 0xff] & 8;
}
