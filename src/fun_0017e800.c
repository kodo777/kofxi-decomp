#include "symbols.h"

extern void FUN_00173920(void);

/* actor_queueDraw 0x17E800, 16 bytes */
/* desc: Passes the actor to FUN_00173920, which appends it to a per-frame list; it is skipped on blink frames. */
void actor_queueDraw(void)
{
    FUN_00173920();
}
