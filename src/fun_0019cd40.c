#include "symbols.h"

typedef struct { short a, b, c, d; } E8;

/* FUN_0019cd40 0x19CD40, 32 bytes */
void FUN_0019cd40(char *a, unsigned short i)
{
    E8 *p = (E8 *)(a + 0x100) + i;
    p->a = 0x2C0;
}
