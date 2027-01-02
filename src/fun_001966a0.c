#include "symbols.h"
extern int actor_clashCompareRanks(unsigned char *a0, unsigned char *a1);

/* actor_clashCheckRanked_3 0x1966a0, 16 bytes */
/* desc: identical body to actor_clashCheckRanked */
int actor_clashCheckRanked_3(unsigned char *a0, unsigned char *a1)
{
    return actor_clashCompareRanks(a0, a1);
}
