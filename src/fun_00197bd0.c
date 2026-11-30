#include "symbols.h"

/* actor_runLinkSwaps 0x197BD0, 16 bytes */
/* desc: wrapper that runs the linked-actor role swap pass after the queued hit checks */
void actor_runLinkSwaps(void)
{
    actor_updateLinkSwaps();
}
