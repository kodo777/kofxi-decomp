#include "symbols.h"

extern int actor_requestScriptJump(char *p, unsigned short v);
extern int math_compareOp(int a, int b, int op);

/* bullet_cmdJumpIfSideValueSum 0x148040, 144 bytes */
/* desc: Script command that jumps when the summed member values of its side pass the comparison. */
int bullet_cmdJumpIfSideValueSum(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    short c = a[1];
    unsigned short op = a[2];
    short r = side_sumMemberHealth((*(unsigned int *)(b + 0xdc) & 0xc) >> 2);
    if ((unsigned short)math_compareOp(r, c, op)) {
        actor_requestScriptJump(b, v);
    }
    return 3;
}
