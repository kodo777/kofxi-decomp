#include "symbols.h"

typedef int (*Fn194)(int, int, int);
extern unsigned char D_365BC0[];
extern Fn194 D_365EA0[];
extern char *g_9bd148;

/* desc: Box check handler that returns -1 for kinds 15-27 and 0 otherwise. */
int actor_boxCheckRejectKinds15To27(int a, unsigned char b)
{
    return -((unsigned char)(b - 15) < 13);
}
