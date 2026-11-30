#include "symbols.h"

extern unsigned short g_9bd160;
extern unsigned char D_365BC0[];
extern char *actor_getCharHitTable(unsigned short a, unsigned char b);

/* actor_attackCheckRemapKind 0x194D80, 144 bytes */
/* desc: Box check handler that remaps a character-specific kind through the character table and dispatches to that handler. */
short actor_attackCheckRemapKind(int a, int b, int c)
{
    unsigned char *p = (unsigned char *)actor_getCharHitTable(g_9bd160, 2);
    unsigned char t = D_365BC0[(unsigned char)(p[(unsigned char)((unsigned char)b - 0x70)] + 0x80)];
    return ((int (*)(unsigned char, int, int))g_365d00[t])(t, b, c);
}
