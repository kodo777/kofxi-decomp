#include "symbols.h"

extern int FUN_00128ef8(void);

/* rand_unitFloat 0x19F120, 96 bytes */
float rand_unitFloat(void)
{
    return (float)(FUN_00128ef8() % 1000000) / 1000000.0;
}
