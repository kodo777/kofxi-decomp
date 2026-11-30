#include "symbols.h"

/* fun_0018dcc0 0x18DCC0, 96 bytes */
/* desc: Returns the indexed table from the shared (id 0xFF) or per-character CPU decision data. */
int com_getDecisionTable(unsigned char a, unsigned char b)
{
    int base;
    if (a == 0xFF) {
        base = com_getCommonDecisionData();
    } else {
        base = com_getCharDecisionData(a);
    }
    if (base != 0) {
        return base + *(unsigned short *)(base + b * 2);
    }
    return 0;
}
