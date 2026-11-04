/* NON-MATCHING best attempt: best 98.2%: only lui/register allocation of the six global stores differs (target lui order a0=0x4170 before v1/v0 hi parts); tried store orders, if/else form, local data ptr */
#include "symbols.h"

typedef struct { char pad[0x10]; char *data; } TaskRec;
extern TaskRec *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_0019ba00(void);

/* FUN_0019b970 0x19B970, 144 bytes */
void FUN_0019b970(void)
{
    TaskRec *t;
    g_9bd4f8 = 0;
    g_9bd580 = 15.0f;
    g_9bd524 = 0;
    g_9bd520 = 0;
    g_9bd52c = 0;
    g_9bd528 = 0;
    t = task_create(FUN_0019ba00, s_3def18, 4, 3, 0);
    if (t != 0) {
        char *d = t->data;
        d[1] = 0;
        d[0] = 0;
    } else {
        g_9bd4f8 = -1;
    }
}
