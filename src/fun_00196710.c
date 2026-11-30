#include "symbols.h"
extern void FUN_00196860(void);

/* actor_clashCheckThreshold 0x196710, 16 bytes */
/* desc: Box pair handler thunk that tail-calls the threshold check FUN_00196860. */
void actor_clashCheckThreshold(void)
{
    FUN_00196860();
}
