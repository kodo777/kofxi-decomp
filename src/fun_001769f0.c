#include "symbols.h"

/* FUN_001769f0 0x1769F0, 48 bytes */
signed char FUN_001769f0(unsigned char c)
{
    return g_ctype_tbl[c] & 1;
}
