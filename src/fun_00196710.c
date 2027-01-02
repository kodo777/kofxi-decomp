#include "symbols.h"
extern int actor_clashCompareThreshold(unsigned char *a0, unsigned char *a1);

/* actor_clashCheckThreshold 0x196710, 16 bytes */
/* desc: Box pair handler thunk that tail-calls the threshold check actor_clashCompareThreshold. */
int actor_clashCheckThreshold(unsigned char *a0, unsigned char *a1)
{
    return actor_clashCompareThreshold(a0, a1);
}
