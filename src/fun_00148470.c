#include "symbols.h"

extern int actor_requestScriptJump(char *p, unsigned short v);
extern int math_compareOp(int a, int b, int op);

/* fun_00148470 0x148470, 96 bytes */
/* desc: Script command that jumps when the halfword global at 0x9BDA60, apparently the round timer, passes the comparison. */
int bullet_cmdJumpIfRoundTime(unsigned short *p, char *b)
{
    unsigned short v = p[0];
    if ((unsigned short)math_compareOp(g_9bda60.seconds, p[1], p[2])) {
        actor_requestScriptJump(b, v);
    }
    return 3;
}
