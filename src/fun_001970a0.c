#include "symbols.h"

extern unsigned short g_9bd160;
extern int actor_getAttackParam(unsigned short, unsigned char, int);

/* FUN_001970a0 0x1970A0, 48 bytes */
unsigned char FUN_001970a0(int a)
{
    return actor_getAttackParam(g_9bd160, a, 0);
}
