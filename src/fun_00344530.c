#include "symbols.h"

/* net_kddiBootEnter 0x344530, 144 bytes */
/* desc: Goes through FUN_00300eb0 and then on to net_kddiCheckCard. */
void net_kddiBootEnter(void)
{
    scene_setCurrentAndNext((int)FUN_00300eb0, (SceneFn)net_kddiCheckCard);
}

void D_344550(void)
{
    int v;
    v = net_stepPingPongBar();
    FUN_0020a460();
    FUN_0020e910(g_1de4378, s_3d4680, s_3d47f0);
    FUN_0020e310(s_3d4680, s_3d4770);
    FUN_0020e790((int)s_3d4680, (unsigned short *)s_3d4860, v);
}
