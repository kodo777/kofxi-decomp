#include "symbols.h"

/* fx_opSetTimer 0x156C40, 16 bytes */
/* desc: script op: writes the argument byte into the timer at +0x266 */
int fx_opSetTimer(unsigned char *a, char *b)
{
    *(short *)(b + 0x266) = *a;
    return 2;
}
