#include "symbols.h"

typedef struct { short a; short b; short c; short d; } E8;
typedef struct { char pad[0x100]; E8 e[1]; } S;

/* actor_setEntry100Type2C0Dur0 0x19D160, 32 bytes */
/* desc: Writes 0x2C0 and 0 into the first and third halfwords of the indexed 8-byte entry at actor+0x100. */
void actor_setEntry100Type2C0Dur0(S *s, unsigned short i)
{
    s->e[i].a = 0x2C0;
    s->e[i].c = 0;
}
