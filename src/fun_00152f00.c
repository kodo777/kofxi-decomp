#include "symbols.h"

/* stage_getPanelCount 0x152F00, 32 bytes */
/* desc: Returns the number of panel records in stage parameter section 10. */
unsigned short stage_getPanelCount(void)
{
    return *(unsigned short *)stage_getParamSection(10);
}
