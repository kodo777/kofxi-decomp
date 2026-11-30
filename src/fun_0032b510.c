#include "symbols.h"

extern int math_compareOp(int a, int b, int op);
extern void actor_requestScriptJump(void *p, int v);

typedef struct {
    char pad[0x242];
    unsigned short arr[1];
} S;

/* obj_scriptOpJumpIfVar 0x32B510, 112 bytes */
/* desc: Script opcode that compares a script variable and, if true, requests a jump through the actor script request function. */
int obj_scriptOpJumpIfVar(unsigned short *a, S *b)
{
    int v = a[0];
    if ((unsigned short)math_compareOp(b->arr[a[1]], a[2], a[3])) {
        actor_requestScriptJump(b, v);
    }
    return 4;
}
