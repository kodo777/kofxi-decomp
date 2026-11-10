#include "symbols.h"
extern float FUN_0019f230(void);

/* FUN_0032bf10 0x32BF10, 256 bytes */
int FUN_0032bf10(unsigned short *a, unsigned short *b)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    b[(unsigned short)i + 289] += n * FUN_0019f230();
    return 2;
}
