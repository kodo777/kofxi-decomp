#include "symbols.h"

extern void FUN_001859f0(unsigned char *p, short b);

/* side_startShiftShortHanded 0x1859E0, 16 bytes */
/* desc: Forwards to the shift routine when not all team members remain. */
void side_startShiftShortHanded(unsigned char *p, short b)
{
    FUN_001859f0(p, b);
}
