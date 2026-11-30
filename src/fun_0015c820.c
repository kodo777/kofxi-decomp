#include "symbols.h"

/* fx_addFollowObject 0x15C820, 80 bytes */
/* desc: Appends the spawned task's object to the 32-entry follow list and stores its offset from the followed actor. */
void fx_addFollowObject(char *a, short b, short c)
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
