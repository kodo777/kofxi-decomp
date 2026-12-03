#include "symbols.h"

extern unsigned short *actor_getOwnerActor(char *p);
extern int actor_requestScriptJump(char *p, unsigned short v);
extern unsigned short math_compareOp(int a, int b, int c);

/* bullet_cmdJumpIfOwnerVar 0x145550, 144 bytes */
/* desc: Script command that jumps when one of the owner's script variables passes a comparison. */
int bullet_cmdJumpIfOwnerVar(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    unsigned short n = a[1];
    unsigned short x = a[2];
    unsigned short y = a[3];
    unsigned short *q =actor_getOwnerActor(b);
    if (math_compareOp((q + 0x203)[n], x, y) != 0) {
        actor_requestScriptJump(b, v);
    }
    return 4;
}
