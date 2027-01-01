#include "symbols.h"

extern char s_362b60[];
extern int actor_checkCommandList(int, char *, int, int);

/* actor_checkRunStopCommands 0x169FD0, 48 bytes */
/* desc: Checks the command list that actor_checkRunStop tries before it stops the run. */
unsigned short actor_checkRunStopCommands(int a0)
{
    return actor_checkCommandList(a0, s_362b60, 2, 1);
}
