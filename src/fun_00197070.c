#include "symbols.h"

extern unsigned short g_9bd160;
extern unsigned char g_9bd070;
extern int actor_getAttackParam(unsigned short, unsigned char, int);

/* actor_loadAttackParam 0x197070, 48 bytes */
/* desc: Looks up the attack parameter for the given box and stores it in a global. */
void actor_loadAttackParam(unsigned char *a)
{
    g_9bd070 = actor_getAttackParam(g_9bd160, a[3], 0);
}
