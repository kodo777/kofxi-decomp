#include "symbols.h"

extern char g_9bbb60;
extern short (*g_363fc0[])(void *);
extern short (*g_363fa0[])(void *);

/* actor_runStateChecks 0x18AEF0, 176 bytes */
/* desc: Runs a table of state checks and returns the first animation id that is not -1. */
short actor_runStateChecks(void *p)
{
    int i;
    int n;
    short (**fp)(void *);
    short r;

    if (*(int *)((char *)p + 0x494) & 1) {
        n = 5;
        fp = g_363fc0;
    } else {
        n = 8;
        fp = g_363fa0;
    }
    for (i = 0; i < n; i++, fp++) {
        g_9bbb60 = i;
        r = (*fp)(p);
        if (r != -1)
            return r;
    }
    return -1;
}
