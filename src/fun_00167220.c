/* funcs.h declares actor_checkCmdMotion void (as the original is): renamed out of the way here, the port's definition returns int */
#define actor_checkCmdMotion actor_checkCmdMotion_funcs_h
#include "symbols.h"
#include "port.h"
#undef actor_checkCmdMotion

/* actor_checkCmdMotion 0x167220, 64 bytes */
/* desc: Command check that passes the entry's input code and flags to the pad command test. */
/* void in the original: actor_checkCmdAll calls it through g_checkTable and tests the v0 it leaves, pad_checkSlotCommand's
   result (the call is its last); the port returns it */
PORT_TYPE(int) actor_checkCmdMotion(char *a, unsigned short *b)
{
    PORT_ONLY(return) pad_checkSlotCommand(actor_getPadSlot(*(int *)(a + 0xdc)), b[2], b[7]);
}
