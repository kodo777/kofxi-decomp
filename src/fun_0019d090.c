#include "symbols.h"

typedef struct { short a, pad, b, pad2; } E;

/* FUN_0019d090 0x19D090, 64 bytes */
void FUN_0019d090(char *p, unsigned short idx)
{
    E *e = (E *)(p + 0x100) + idx;
    e->a = 0x203;
    e->b = 0x1E0;
    *(char *)(p + 0xF7) = 1;
    *(int *)(p + 0x498) |= 0x40;
}
