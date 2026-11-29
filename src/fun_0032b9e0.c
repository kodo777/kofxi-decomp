#include "symbols.h"

typedef struct {
    char pad[564];
    int v234;
    char pad2[628 - 568];
    unsigned char flags;
} S32B9E0;

/* obj_scriptOpEndStepContinue 0x32B9E0, 64 bytes */
/* desc: Script opcode like obj_scriptOpEndStep but which lets interpretation continue in the same frame. */
int obj_scriptOpEndStepContinue(int a, S32B9E0 *p)
{
    if (p->flags & 4) {
        p->v234 = a;
        p->flags &= 0xFB;
        p->flags |= 2;
    } else {
        p->flags &= 0xFD;
    }
    return 0x80;
}
