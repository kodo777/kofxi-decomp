#include "symbols.h"
#include "actor.h"

extern int actor_getOpponentSide(int);
extern int side_countRemainingMembers(unsigned char side);
extern int math_compareOp(int a, int b, int op);
extern int actor_requestScriptJump(char *p, unsigned short v);

/* bullet_cmdJumpIfOpponentRemainingMembers 0x147B20, 128 bytes */
/* desc: Script command that jumps if the opponent side's remaining member count satisfies a comparison. */
int bullet_cmdJumpIfOpponentRemainingMembers(unsigned short *a, char *b)
{
    unsigned short v;
    int s = side_countRemainingMembers(actor_getOpponentSide(((Actor *)b)->id) & 0xff);
    v = a[0];
    if ((unsigned short)math_compareOp(s, a[1], a[2])) {
        actor_requestScriptJump(b, v);
    }
    return 3;
}
