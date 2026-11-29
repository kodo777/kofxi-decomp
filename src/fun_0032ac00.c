#include "symbols.h"

extern int obj_scriptRequest(char *obj, unsigned short v);

/* obj_scriptOpJump 0x32AC00, 48 bytes */
/* desc: Script opcode that requests a switch to another script. */
int obj_scriptOpJump(unsigned short *p, char *obj)
{
    obj_scriptRequest(obj, *p);
    return 1;
}
