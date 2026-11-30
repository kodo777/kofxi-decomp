#include "symbols.h"

typedef int (*Fn194)(int, int, int);
extern unsigned char D_365BC0[];
extern Fn194 D_365EA0[];
extern char *g_9bd148;

/* desc: Box check handler that always returns -1. */
int actor_boxCheckReject(int a, int b)
{
    return -1;
}
