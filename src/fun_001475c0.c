#include "symbols.h"

extern int math_compareOp(int a, int b, int op);
extern void actor_requestScriptJump(void *p, int v);

typedef struct {
    char pad[0xdc];
    unsigned int flags;
} S;

/* desc: Script command that jumps when the halfword at +0x08 of its side member's record passes the comparison. */
int bullet_cmdJumpIfMemberValue(unsigned short *a, S *b)
{
    int v = a[0];
    unsigned int f = b->flags;
    unsigned int g = (f & 0xc) >> 2;
    unsigned int r = (f & 0x30) >> 4;
    if ((unsigned short)math_compareOp(g_sides[g].member[r].s08, (short)a[1], a[2])) {
        actor_requestScriptJump(b, v);
    }
    return 3;
}
