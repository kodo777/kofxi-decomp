#include "symbols.h"

/* actor_catchCondPosture01 0x194120, 64 bytes */
/* desc: Catch condition that passes when the byte at 0x354 is 0 or 1 and flags 0x18 at 0x494 are clear. */
int actor_catchCondPosture01(int a0, char *a1)
{
    if ((unsigned)*(unsigned char *)(a1 + 0x354) < 2U && !(*(int *)(a1 + 0x494) & 0x18)) {
        return 1;
    }
    return 0;
}
