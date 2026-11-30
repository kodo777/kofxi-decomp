#include "symbols.h"

/* com_getCharRangeList 0x18DC80, 64 bytes */
/* desc: Returns one of the sub-lists inside the character's CPU range entry. */
char *com_getCharRangeList(int a0, unsigned short a1, unsigned char a2, unsigned char a3)
{
    char *p = com_getCharRangeData(a0, a1, a2);
    char *r;
    if (p != 0) {
        r = p + ((unsigned short *)p)[a3];
    } else {
        r = 0;
    }
    return r;
}
