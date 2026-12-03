#include "symbols.h"

/* fx_getCodeByActorFlags 0x1565E0, 48 bytes */
/* desc: Returns 0x80 if any of the flags 0x49200 at offset 0x270 is set, otherwise 0x81. */
int fx_getCodeByActorFlags(int a, unsigned char *p)
{
    if (*(int *)(p + 0x270) & 0x49200) {
        return 0x80;
    }
    return 0x81;
}
