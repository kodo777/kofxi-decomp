#include "symbols.h"

extern char s_362af0[];
extern int actor_checkCommandList(int, char *, int, int);

/* actor_checkRollCommands 0x168E10, 80 bytes */
/* desc: Checks the A+B roll command list while the actor is neither busy nor in guard stun. */
unsigned short actor_checkRollCommands(char *a0)
{
    unsigned short r = 0xffff;
    if (!(*(int *)(a0 + 1172) & 0x400) && !(*(int *)(a0 + 1168) & 2)) {
        r = actor_checkCommandList((int)a0, s_362af0, 3, 0);
    }
    return r;
}
