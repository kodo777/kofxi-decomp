#include "symbols.h"

/* result_setDataPointers 0x176330, 64 bytes */
/* desc: sets work pointers from offsets in the loaded block g_9baf68 */
void result_setDataPointers(int *p)
{
    if (g_9baf68 != 0) {
        char *b = g_9baf68 + *(int *)(g_9baf68 + 12);
        p[1] = (int)b;
        p[3] = (int)b;
        p[4] = (int)(g_9baf68 + *(int *)(g_9baf68 + 16));
    }
}
