#include "symbols.h"

/* FUN_0015c820 0x15C820, 80 bytes */
void FUN_0015c820(char *a, short b, short c)
{
    char *p;
    if (a != 0) {
        p = *(char **)(a + 16);
        if (g_9b4060 < 32) {
            g_9b3fe0[g_9b4060++] = (int *)p;
        }
        *(short *)(p + 0x5ec) = b;
        *(short *)(p + 0x5ee) = c;
    }
}
