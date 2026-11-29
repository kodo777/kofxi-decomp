#include "symbols.h"

/* FUN_00152f00 0x152F00, 32 bytes */
unsigned short FUN_00152f00(void)
{
    return *(unsigned short *)stage_getParamSection(10);
}
