#include "symbols.h"

extern char s_362c40[];
extern int actor_checkCommandList(int, char *, int, int);

/* actor_checkHitStunCommands 0x169F60, 64 bytes */
/* desc: Checks the recovery and shift commands that are available only while the actor is being hit. */
unsigned short actor_checkHitStunCommands(int a0)
{
    unsigned short r = 0xffff;
    if (*(unsigned int *)(a0 + 0x494) & 1) {
        r = actor_checkCommandList(a0, s_362c40, 4, 0);
    }
    return r;
}
