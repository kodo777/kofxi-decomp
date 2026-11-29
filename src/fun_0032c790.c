#include "symbols.h"

/* file_resetPackSlots 0x32C790, 64 bytes */
/* desc: Zeroes the six resource block pointers without freeing them. */
void file_resetPackSlots(void)
{
    g_1dcf380 = 0;
    g_1dcf384 = 0;
    g_1dcf388 = 0;
    g_1dcf38c = 0;
    g_1dcf390 = 0;
    g_1dcf394 = 0;
}
