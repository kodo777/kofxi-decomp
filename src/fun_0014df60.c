#include "symbols.h"

extern int side_getPointActor(int p);

/* snd_resolveSeForPointActor 0x14DF60, 80 bytes */
/* desc: Switches the sound's actor to the side's point actor and returns group 3 effect 2. */
int snd_resolveSeForPointActor(int a, int **b)
{
    *b = (int *)side_getPointActor((*b)[55]);
    return (a & ~0xFFF) | 0x302;
}
