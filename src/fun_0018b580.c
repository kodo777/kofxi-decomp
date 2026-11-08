#include "symbols.h"
#include "actor.h"

/* FUN_0018b580 0x18B580, 32 bytes */
void FUN_0018b580(char *p)
{
    ((Actor *)p)->b8c ^= 2;
    ((Actor *)p)->state &= ~1;
}
