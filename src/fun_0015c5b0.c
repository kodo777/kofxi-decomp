#include "symbols.h"

/* actor_resetFrameFxState 0x15C5B0, 16 bytes */
extern void actor_resetFxState(void *o);

/* desc: Wrapper that calls actor_resetFxState when an animation frame is decoded. */
void actor_resetFrameFxState(void *o)
{
    actor_resetFxState(o);
}
