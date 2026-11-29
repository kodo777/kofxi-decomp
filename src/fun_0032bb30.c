#include "symbols.h"

/* obj_scriptOpFinishStep 0x32BB30, 32 bytes */
/* desc: Script opcode that flags the current step as finished so the next end-step opcode advances. */
int obj_scriptOpFinishStep(void *a0, unsigned char *a1)
{
    a1[0x274] |= 4;
    return 0;
}
