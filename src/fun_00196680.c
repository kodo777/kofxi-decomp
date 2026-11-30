#include "symbols.h"
extern void FUN_00196750(void);

/* actor_clashCheckRanked 0x196680, 16 bytes */
/* desc: Box pair handler thunk that tail-calls the rank-comparing check FUN_00196750. */
void actor_clashCheckRanked(void)
{
    FUN_00196750();
}
