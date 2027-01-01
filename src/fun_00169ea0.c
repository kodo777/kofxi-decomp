#include "symbols.h"

extern char s_362b90[];
extern int actor_checkCommandList(int, char *, int, int);

/* actor_checkShiftCommands 0x169EA0, 48 bytes */
/* desc: Checks the two character shift commands, A+C and B+D, one for each partner. */
unsigned short actor_checkShiftCommands(int a0)
{
    return actor_checkCommandList(a0, s_362b90, 2, 0);
}
