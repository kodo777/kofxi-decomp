#include "symbols.h"
#include "port.h"

typedef struct S158800 { char pad[0xdc]; unsigned dc; char pad2[0x5a0 - 0xe0]; int f5a0; } S158800;
typedef struct E158800 { int v; char pad[0x20]; } E158800;
typedef struct A158800 { short a; char pad[6]; short b; } A158800;

extern E158800 g_9b4084[];
extern Task *fx_createEffectTask(Task *, int, void *, int, int, int);

/* fx_cmdSpawnIssueCode 0x158800, 176 bytes */
/* desc: spawns the FUN_001586b0 task with a code built from two parameters */
/* void in the original: fx_runCommand calls it through g_35e940 and writes through the v0 it leaves, which is
   fx_createEffectTask's result on every path (nothing after the call writes v0); the port returns it */
PORT_TYPE(Task *) fx_cmdSpawnIssueCode(int a0, Task *o, A158800 *a)
{
    S158800 *s = ((S158800 *)o->work);
    int v = (a->a << 16) + a->b;
    Task *r = fx_createEffectTask(o, 0, fx_issueCodeTask, 0, 0, 0);
    if (r) {
        S158800 *t = ((S158800 *)r->work);
        unsigned d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x10000;
        t->dc = d;
        g_9b4084[(d & 0xc) >> 2].v = v;
        t->f5a0 = s->f5a0;
    }
    PORT_RETURN(r)
}
