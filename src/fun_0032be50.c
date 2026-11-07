#include "symbols.h"

extern float FUN_0019f230(void);

/* FUN_0032be50 0x32BE50, 192 bytes */
int FUN_0032be50(unsigned short *a, char *b)
{
    unsigned short i = a[0];
    unsigned int n = a[1];
    ((unsigned short *)(b + 578))[i] = (unsigned short)((float)n * FUN_0019f230());
    return 2;
}
