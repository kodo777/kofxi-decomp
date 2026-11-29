#include "symbols.h"

/* pause_setCommandListPage 0x312250, 80 bytes */
/* desc: Selects the command list character and page, keeping the old page for the same character when the page is 0xFF. */
void pause_setCommandListPage(int a, int b)
{
    if ((b & 0xff) == 0xff) {
        if (g_1d4d940 == (a & 0xff))
            b = (unsigned char)g_1d4d938;
        else
            b = 0;
    }
    g_1d4d940 = a & 0xff;
    g_1d4d938 = b & 0xff;
}
