#include "symbols.h"
#include "port.h"

extern int actor_getCharParamTable(int a, int b);

/* actor_getCharCmdList 0x166240, 128 bytes */
/* desc: Fetches one of the character's four command lists (parameter tables 0 to 3). */
int actor_getCharCmdList(unsigned char a, unsigned char b)
{
    switch (b) {
    case 0:
        return actor_getCharParamTable(a, 0);
    case 1:
        return actor_getCharParamTable(a, 1);
    case 2:
        return actor_getCharParamTable(a, 2);
    case 3:
        return actor_getCharParamTable(a, 3);
    }
    /* b > 3: the PS2 returns whatever v0 holds (no caller passes one) */
    PORT_RETURN(0)
}
