#include "symbols.h"

/* pause_setPage 0x3059E0, 16 bytes */
/* desc: Stores the function that runs as the current pause menu page. */
void pause_setPage(int a)
{
    g_1d11d40 = a;
}
