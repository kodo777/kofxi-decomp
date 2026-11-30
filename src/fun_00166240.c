#include "symbols.h"

extern void actor_getCharParamTable(int a, int b);

/* actor_getCharCmdList 0x166240, 128 bytes */
/* desc: Fetches one of the character's four command lists (parameter tables 0 to 3). */
void actor_getCharCmdList(unsigned char a, unsigned char b)
{
    switch (b) {
    case 0:
        actor_getCharParamTable(a, 0);
        break;
    case 1:
        actor_getCharParamTable(a, 1);
        break;
    case 2:
        actor_getCharParamTable(a, 2);
        break;
    case 3:
        actor_getCharParamTable(a, 3);
        break;
    }
}
