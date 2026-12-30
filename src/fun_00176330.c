#include "symbols.h"

/* result_setDataPointers 0x176330, 64 bytes */
/* desc: sets work pointers from offsets in the loaded block g_9baf68 */
void result_setDataPointers(int *p)
{
    if (g_9baf68 != 0) {
        char *b = (char *)g_9baf68 + g_9baf68->off0c;
        p[1] = (int)b;
        p[3] = (int)b;
        p[4] = (int)((char *)g_9baf68 + g_9baf68->off10);
    }
}
