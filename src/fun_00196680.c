#include "symbols.h"
extern int FUN_00196750(unsigned char *a0, unsigned char *a1);

/* actor_clashCheckRanked 0x196680, 16 bytes */
/* desc: Box pair handler thunk that tail-calls the rank-comparing check FUN_00196750. */
int actor_clashCheckRanked(unsigned char *a0, unsigned char *a1)
{
    return FUN_00196750(a0, a1);
}
