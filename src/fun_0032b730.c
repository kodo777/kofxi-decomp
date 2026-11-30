#include "symbols.h"

typedef struct {
    char pad[0x242];
    unsigned short arr[1];
} S;

extern S *task_getParentWork(int a);
extern int math_compareOp(int a, int b, int op);
extern void actor_requestScriptJump(void *p, int v);

/* obj_scriptOpJumpIfParentVar 0x32B730, 144 bytes */
/* desc: Script opcode that compares one of the parent's script variables and, if true, requests a jump. */
int obj_scriptOpJumpIfParentVar(unsigned short *a, void *b, int c)
{
    int v = a[0];
    unsigned short i = a[1];
    unsigned short x = a[2];
    unsigned short y = a[3];
    S *s = task_getParentWork(c);
    if (math_compareOp(s->arr[i], x, y) & 0xffff) {
        actor_requestScriptJump(b, v);
    }
    return 4;
}
