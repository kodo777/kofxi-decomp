#include "symbols.h"

extern int actor_requestScriptJump(char *p, unsigned short v);
extern char *side_getPointActor(int p);
extern int math_compareOp(int a, int b, int op);

/* bullet_cmdJumpIfActorSideValueSum 0x1480d0, 160 bytes */
/* desc: Script command that jumps when the summed member values of the linked actor's side pass the comparison. */
int bullet_cmdJumpIfActorSideValueSum(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    short c = a[1];
    unsigned short op = a[2];
    char *p = side_getPointActor(*(int *)(b + 0xdc));
    short r = side_sumMemberHealth((*(unsigned int *)(p + 0xdc) & 0xc) >> 2);
    if ((unsigned short)math_compareOp(r, c, op)) {
        actor_requestScriptJump(b, v);
    }
    return 3;
}
