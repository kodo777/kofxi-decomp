#include "symbols.h"
extern int actor_clashCompareRanks(unsigned char *a0, unsigned char *a1);

/* actor_clashCheckRanked 0x196680, 16 bytes */
/* desc: Box pair handler thunk that tail-calls the rank-comparing check actor_clashCompareRanks. */
int actor_clashCheckRanked(unsigned char *a0, unsigned char *a1)
{
    return actor_clashCompareRanks(a0, a1);
}
