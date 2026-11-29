#include "symbols.h"

extern unsigned short g_9bd160;
extern unsigned char g_9bd070;
extern int actor_getAttackParam(unsigned short, unsigned char, int);

/* FUN_00197070 0x197070, 48 bytes */
void FUN_00197070(unsigned char *a)
{
    g_9bd070 = actor_getAttackParam(g_9bd160, a[3], 0);
}
