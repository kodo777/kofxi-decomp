#include "symbols.h"

/* stage_getObjectCount 0x152EE0, 32 bytes */
/* desc: Returns the number of object records in stage parameter section 11. */
unsigned short stage_getObjectCount(void)
{
    return *(unsigned short *)stage_getParamSection(11);
}
