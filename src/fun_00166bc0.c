#include "symbols.h"

/* actor_checkCmdAll 0x166BC0, 128 bytes */
/* desc: Runs all twelve command check functions in g_checkTable and returns 1 only if every one passes. */
int actor_checkCmdAll(int a, int b)
{
    int i;
    for (i = 0; i < 12; i++) {
        if (!g_checkTable[i](a, b)) {
            return 0;
        }
    }
    return 1;
}
