#include "symbols.h"

extern void FUN_002099d0(SceneFn fn);

/* net_screenEnterLoop 0x343420, 64 bytes */
/* desc: Counts g_frameA down to zero and then switches to the stored next state. */
void net_screenEnterLoop(void)
{
    if (--g_frameA <= 0) {
        FUN_002099d0(g_92f78c);
    }
}
