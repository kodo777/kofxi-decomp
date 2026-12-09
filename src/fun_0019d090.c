#include "symbols.h"

typedef struct { short a, pad, b, pad2; } E;

/* actor_setEntry100Type203Dur480Visible 0x19D090, 64 bytes */
/* desc: Writes 0x203 and 0x1E0 into the indexed 8-byte entry at actor+0x100, sets byte 0xF7 to 1 and flag 0x40 at 0x498. */
void actor_setEntry100Type203Dur480Visible(char *p, unsigned short idx)
{
    E *e = (E *)(p + 0x100) + idx;
    e->a = 0x203;
    e->b = 0x1E0;
    *(char *)(p + 0xF7) = 1;
    *(int *)(p + 0x498) |= 0x40;
}
