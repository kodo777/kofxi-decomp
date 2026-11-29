#include "symbols.h"

/* bullet_cmdSetSpawnArea 0x1476C0, 80 bytes */
/* desc: Script command that stores the position, random ranges and extra value used by the random spawn commands. */
int bullet_cmdSetSpawnArea(short *p)
{
    g_415cc8 = p[0];
    g_415cca = p[1];
    g_415ccc = ((unsigned short *)p)[2];
    g_415cce = ((unsigned short *)p)[3];
    g_415cd0 = ((unsigned short *)p)[4];
    return 5;
}
