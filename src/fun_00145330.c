#include "symbols.h"

extern int math_compareOp(int a, int b, int op);
extern void actor_requestScriptJump(void *p, int v);

typedef struct {
    char pad[0x406];
    unsigned short arr[1];
} S;

/* desc: Script command that jumps when a script variable passes a comparison. */
int bullet_cmdJumpIfVar(unsigned short *a, S *b)
{
    int v = a[0];
    if ((unsigned short)math_compareOp(b->arr[a[1]], a[2], a[3])) {
        actor_requestScriptJump(b, v);
    }
    return 4;
}
