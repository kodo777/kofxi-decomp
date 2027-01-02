#include "symbols.h"
extern int actor_clashCompareThreshold(unsigned char *a0, unsigned char *a1);

/* actor_clashCheckThreshold_4 0x196740, 16 bytes */
/* desc: identical body to actor_clashCheckThreshold */
int actor_clashCheckThreshold_4(unsigned char *a0, unsigned char *a1)
{
    return actor_clashCompareThreshold(a0, a1);
}
