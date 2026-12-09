#include "symbols.h"

typedef struct E19c5f0 { short x; short pad; short y; short pad2; } E19c5f0;
typedef struct S19c5f0 {
    char pad0[0xF7];
    unsigned char f7;
    char pad1[0x100 - 0xF8];
    E19c5f0 e[1];
    char pad2[0x498 - 0x108];
    int flags;
} S19c5f0;

/* actor_setEntry100Type243Dur480Visible 0x19C5F0, 64 bytes */
/* desc: Writes 0x243 and 0x1E0 into the indexed 8-byte entry at actor+0x100, sets byte 0xF7 to 1 and flag 0x40 at 0x498. */
void actor_setEntry100Type243Dur480Visible(S19c5f0 *p, unsigned short idx)
{
    p->e[idx].x = 0x243;
    p->e[idx].y = 0x1E0;
    p->f7 = 1;
    p->flags |= 0x40;
}
