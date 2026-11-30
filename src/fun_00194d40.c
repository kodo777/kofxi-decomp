#include "symbols.h"

extern unsigned char g_9bd078;

/* actor_attackCheckSetParam 0x194D40, 64 bytes */
/* desc: Box check handler that stores an attack parameter of the current character and returns 0. */
int actor_attackCheckSetParam(int a, int b, int c)
{
    g_9bd078 = actor_getCheckAttackParam0(c);
    return 0;
}

/* 0x194D70 */
/* desc: Box check handler that always returns 0 so checking continues. */
int actor_attackCheckPass(void)
{
    return 0;
}
