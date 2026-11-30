#include "symbols.h"

extern char s_3d7c90[];
extern char s_3d7d90[];
extern char s_3d7e50[];

/* net_lobbyMenuDraw 0x34B350, 80 bytes */
/* desc: Display task for the lobby menu paired with net_lobbyMenuLoop. */
void net_lobbyMenuDraw(void)
{
    FUN_0020a460();
    FUN_0020e910(g_1de4378, s_3d7c90, s_3d7e50);
    FUN_0020e310(s_3d7c90, s_3d7d90);
}
