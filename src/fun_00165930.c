#include "symbols.h"

extern void side_getSlot1ActorById(int);

/* FUN_00165930 0x165930, 32 bytes */
int FUN_00165930(int *a)
{
    side_getSlot1ActorById(a[55]);
    return 0;
}
