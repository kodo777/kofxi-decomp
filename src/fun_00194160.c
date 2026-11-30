#include "symbols.h"

/* actor_catchCondPosture0 0x194160, 48 bytes */
/* desc: Catch condition that requires the byte at 0x354 to be 0 and then applies the common 0/1 test. */
int actor_catchCondPosture0(int a0, char *a1)
{
    if (*(unsigned char *)(a1 + 0x354) == 0) {
        return actor_catchCondPosture01(a0, a1);
    }
    return 0;
}
