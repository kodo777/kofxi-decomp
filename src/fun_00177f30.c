#include "symbols.h"

extern char g_9ba780[];
extern int g_9bace0;

/* result_resetLoadState 0x177F30, 64 bytes */
/* desc: Frees the previous buffer and resets the demo load globals and object tables before the data is checked. */
void result_resetLoadState(void)
{
    heap_freeAndClear((int *)g_9ba780);
    file_setUnpackDone();
    result_initLoadTables();
    g_9bace0 = 0;
    result_resetObjTables();
}
