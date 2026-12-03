#include "symbols.h"

/* net_isLobbyTypeZero 0x342E90, 32 bytes */
/* desc: Returns true when the lobby type in g_1dedd90 is 0. */
int net_isLobbyTypeZero(void)
{
    return g_1dedd90 == 0;
}
