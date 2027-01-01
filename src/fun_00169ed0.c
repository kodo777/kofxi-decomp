#include "symbols.h"

extern char s_362bc0[];
extern int actor_checkCommandList(int, char *, int, int);
extern void actor_setColorEffect(int, int, int);

/* actor_checkBusyCancelCommands 0x169ED0, 144 bytes */
/* desc: Checks the roll and shift commands that cancel a move in progress and applies a colour effect when the returned cancel
 * condition calls for it. */
unsigned short actor_checkBusyCancelCommands(int a0)
{
    unsigned short r = 0xffff;
    if (*(unsigned int *)(a0 + 0x490) & 2) {
        unsigned int v = actor_checkCommandList(a0, s_362bc0, 5, 0);
        r = v;
        if (r != 0xffff && (((v >> 16) & 0xffff) & -32771L)) {
            actor_setColorEffect(a0, 4, 8);
        }
    }
    return r;
}
