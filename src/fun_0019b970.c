#include "symbols.h"

extern void FUN_0019ba00(void);

/* FUN_0019b970 0x19B970, 144 bytes */
void FUN_0019b970(void)
{
    Task *t;
    g_9bd580 = 15.0f;
    g_9bd4f8 = 0;
    g_9bd520 = 0;
    g_9bd524 = 0;
    g_9bd528 = 0;
    g_9bd52c = 0;
    t = task_create(FUN_0019ba00, s_3def18, 4, 3, 0);
    if (t != 0) {
        char *d = t->work;
        d[1] = 0;
        d[0] = 0;
    } else {
        g_9bd4f8 = -1;
    }
}
