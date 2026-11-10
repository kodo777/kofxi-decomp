#include "symbols.h"
extern float rand_unitFloat(void);
extern unsigned short *FUN_001559f0(int);

/* FUN_00148990 0x148990, 208 bytes */
int FUN_00148990(unsigned short *a, int b, int c)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    unsigned short *q = FUN_001559f0(c);
    q[(unsigned short)i + 0x203] = n * rand_unitFloat();
    return 2;
}
