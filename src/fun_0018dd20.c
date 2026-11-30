#include "symbols.h"

extern char *com_getCommonParamData(void);

/* com_getCommonParamTable 0x18DD20, 64 bytes */
/* desc: Returns the indexed table inside the shared CPU parameter data. */
int com_getCommonParamTable(int idx)
{
    char *base = com_getCommonParamData();
    return base ? (int)base + *(unsigned short *)(base + (idx & 0xFF) * 2) : 0;
}
