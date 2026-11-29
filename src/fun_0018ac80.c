#include "symbols.h"

/* FUN_0018ac80 0x18AC80, 80 bytes */
int FUN_0018ac80(Actor *p)
{
    if ((*(unsigned *)(((char *)p) + 0x498) & 0x2000) && (*(unsigned *)(((char *)p) + 0x490) & 0x2000)
        && p->i01c < 0 && p->s002 >= 0x220) {
        return 1;
    }
    return 0;
}
