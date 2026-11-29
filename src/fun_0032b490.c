#include "symbols.h"

typedef struct { char pad[0x242]; unsigned short v[1]; } S32b490;

/* obj_scriptOpSetVar 0x32B490, 32 bytes */
/* desc: Script opcode that sets one of the object's script variables. */
int obj_scriptOpSetVar(unsigned short *a0, S32b490 *a1)
{
    a1->v[a0[0]] = a0[1];
    return 2;
}
