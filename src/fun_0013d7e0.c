#include "symbols.h"

extern int side_getPointActor(int p);
short actor_getHealth(unsigned int a);

/* fun_0013d7e0 0x13D7E0, 128 bytes */
/* desc: Returns 1 or 2 depending on whether the actor has more health than the opponent. */
int com_getHealthCompareRank(char *a)
{
    char *o;
    int v;

    o = (char *)side_getPointActor(*(int *)(a + 220));
    if (o == 0) {
        return 1;
    }
    v = (short)actor_getHealth(*(unsigned int *)(a + 220));
    if ((short)actor_getHealth(*(unsigned int *)(o + 220)) < v) {
        return 1;
    }
    return 2;
}
