#include "symbols.h"

typedef struct { short a, b, c, d; } E8;

/* FUN_0019c920 0x19C920, 32 bytes */
void FUN_0019c920(char *a, unsigned short i)
{
    E8 *p = (E8 *)(a + 0x100) + i;
    p->a = 0x203;
    p->c = 0x258;
}
