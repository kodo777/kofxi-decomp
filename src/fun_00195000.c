#include "symbols.h"

typedef int (*Fn194)(int, int, int);
extern unsigned char D_365BC0[];
extern Fn194 D_365EA0[];
extern char *g_9bd148;

/* desc: Box check handler that returns 0 only for kind 0x6F and -1 otherwise. */
int actor_boxCheckOnlyKind6F(int a, unsigned char b)
{
    return b != 0x6f ? -1 : 0;
}
