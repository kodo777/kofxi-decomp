#include "symbols.h"

extern char s_362b40[];
extern int actor_checkCommandList(int, char *, int, int);

/* actor_checkTauntCommand 0x169FA0, 48 bytes */
/* desc: Checks the single-entry command list for the taunt button. */
unsigned short actor_checkTauntCommand(int a0)
{
    return actor_checkCommandList(a0, s_362b40, 1, 1);
}
