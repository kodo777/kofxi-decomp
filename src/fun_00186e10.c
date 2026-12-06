#include "symbols.h"

extern void actor_applyPendingStockGains(void);
extern void actor_runBoxMaskHandlerBits67(void *p);
extern void actor_runBoxMaskHandlerBits23(void *p);

/* fun_00186e10 0x186E10, 96 bytes */
/* desc: Per-frame follow-up for an actor: gauge gains, camera offset, timer copies and flag handlers. */
void actor_runPostUpdate(Actor *p)
{
    if (p->id & 0x300) {
        actor_applyPendingStockGains();
    }
    actor_applyCamOffsetX((Actor *)(((char *)p)));
    actor_tickHitCheckTimer((Actor *)(((char *)p)));
    actor_tickCatchCheckTimer((Actor *)(((char *)p)));
    actor_runBoxMaskHandlerBits67(((char *)p));
    actor_runBoxMaskHandlerBits23(((char *)p));
}
