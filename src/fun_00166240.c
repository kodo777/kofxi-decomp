#include "symbols.h"

extern void actor_getCharParamTable(int a, int b);

/* FUN_00166240 0x166240, 128 bytes */
void FUN_00166240(unsigned char a, unsigned char b)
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
