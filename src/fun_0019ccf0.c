#include "symbols.h"

typedef struct { short a, b, c, d; } E8;

/* FUN_0019ccf0 0x19CCF0, 32 bytes */
void FUN_0019ccf0(char *a, unsigned short i)
{
    E8 *p = (E8 *)(a + 0x100) + i;
    p->a = 0x207;
    p->c = 0x258;
}
