#include "symbols.h"

/* actor_dispatchAttackCheck 0x194CF0, 80 bytes */
/* desc: Calls the box check handler selected by the attack class index. */
short actor_dispatchAttackCheck(unsigned char idx)
{
    return g_365d00[idx]();
}

int func_00194D30(void)
{
    return -1;
}
