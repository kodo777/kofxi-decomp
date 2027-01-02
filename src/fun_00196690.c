#include "symbols.h"
/* actor_clashCheckRanked_2 0x196690, 16 bytes */
extern int actor_clashCompareRanks(unsigned char *a0, unsigned char *a1);

/* desc: identical body to actor_clashCheckRanked */
int actor_clashCheckRanked_2(unsigned char *a0, unsigned char *a1)
{
    return actor_clashCompareRanks(a0, a1);
}
