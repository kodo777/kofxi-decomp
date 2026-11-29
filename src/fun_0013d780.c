#include "symbols.h"

short FUN_0018a210(unsigned int a);

/* fun_0013d780 0x13D780, 96 bytes */
/* desc: Maps the actor's current health into one of four rank values. */
int com_getHealthRank(char *p)
{
    short v = FUN_0018a210(*(unsigned int *)(p + 0xdc));
    if (v >= 84) {
        return 0;
    } else if (v >= 56) {
        return 1;
    } else if (v >= 28) {
        return 2;
    } else {
        return 3;
    }
}
