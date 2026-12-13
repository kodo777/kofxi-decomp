#include "symbols.h"
extern int FUN_00196860(unsigned char *a0, unsigned char *a1);

/* actor_clashCheckThreshold 0x196710, 16 bytes */
/* desc: Box pair handler thunk that tail-calls the threshold check FUN_00196860. */
int actor_clashCheckThreshold(unsigned char *a0, unsigned char *a1)
{
    return FUN_00196860(a0, a1);
}
