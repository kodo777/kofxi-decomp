#include "symbols.h"
extern int actor_clashCompareThreshold(unsigned char *a0, unsigned char *a1);

/* actor_clashCheckThreshold_2 0x196720, 16 bytes */
/* desc: identical body to actor_clashCheckThreshold */
int actor_clashCheckThreshold_2(unsigned char *a0, unsigned char *a1)
{
    return actor_clashCompareThreshold(a0, a1);
}
