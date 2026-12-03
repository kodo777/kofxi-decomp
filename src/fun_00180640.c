#include "symbols.h"
extern int actor_pickActivationMove(void *a, void *b);

/* actor_getActivationMove 0x180640, 128 bytes */
/* desc: Selects between the two activation move lookups according to the request kind and actor flags. */
short actor_getActivationMove(char *a, char *b)
{
    short r = -1;
    int t = *(unsigned char *)(b + 12);
    if (t >= 27 && t < 32) {
        r = actor_selectActivationType(a, b);
    }
    if (!(*(int *)(a + 1328) & 0xc00)) {
        r = actor_pickActivationMove(a, b);
    }
    return r;
}
