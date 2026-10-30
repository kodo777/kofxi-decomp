#include "symbols.h"

/* FUN_00176330 0x176330, 64 bytes */
void FUN_00176330(int *p)
{
    if (g_9baf68 != 0) {
        char *b = g_9baf68 + *(int *)(g_9baf68 + 12);
        p[1] = (int)b;
        p[3] = (int)b;
        p[4] = (int)(g_9baf68 + *(int *)(g_9baf68 + 16));
    }
}
