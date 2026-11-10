#include "symbols.h"
extern float rand_unitFloat(void);

/* FUN_00148790 0x148790, 256 bytes */
int FUN_00148790(unsigned short *a, unsigned short *b)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    b[(unsigned short)i + 515] += n * rand_unitFloat();
    return 2;
}
