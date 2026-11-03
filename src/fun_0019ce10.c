#include "symbols.h"

typedef struct { short a, b, c, d; } E8;

/* FUN_0019ce10 0x19CE10, 32 bytes */
void FUN_0019ce10(char *a, unsigned short i)
{
    E8 *p = (E8 *)(a + 0x100) + i;
    p->d = 0;
}
