#include "symbols.h"
extern float FUN_0019f230(void);
extern void *FUN_001559f0(int);

/* FUN_0032c1e0 0x32C1E0, 256 bytes */
int FUN_0032c1e0(unsigned short *a, int b, int c)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    unsigned short *base = (unsigned short *)FUN_001559f0(c);
    base[(unsigned short)i + 289] += n * FUN_0019f230();
    return 2;
}
