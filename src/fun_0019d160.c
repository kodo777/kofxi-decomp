#include "symbols.h"

typedef struct { short a; short b; short c; short d; } E8;
typedef struct { char pad[0x100]; E8 e[1]; } S;

/* FUN_0019d160 0x19D160, 32 bytes */
void FUN_0019d160(S *s, unsigned short i)
{
    s->e[i].a = 0x2C0;
    s->e[i].c = 0;
}
