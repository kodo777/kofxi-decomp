#include "symbols.h"

/* result_isDataLoaded 0x1770C0, 16 bytes */
/* desc: Returns whether the result/demo data pointer is set. */
int result_isDataLoaded(void)
{
    return g_9baf68 != 0;
}
