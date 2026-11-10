#include "symbols.h"
extern float rand_unitFloat(void);
extern void *FUN_001559f0(int);

/* FUN_00148a60 0x148A60, 256 bytes */
int FUN_00148a60(unsigned short *a, int b, int c)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    unsigned short *base = (unsigned short *)FUN_001559f0(c);
    base[(unsigned short)i + 515] += n * rand_unitFloat();
    return 2;
}
