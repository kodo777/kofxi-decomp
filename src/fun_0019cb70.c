#include "symbols.h"

/* actor_clearPadSlotFlag4 0x19CB70, 64 bytes */
/* desc: Clears pad slot flag 4 on the pad slot derived from the actor's field 0xdc bits 2-3. */
void actor_clearPadSlotFlag4(char *p)
{
    pad_clearSlotFlags((*(unsigned *)(p + 0xdc) & 0xc) >> 2, 4);
}

struct E8 { short a, b, c, d; };
struct S100 { char pad[0x100]; struct E8 e[1]; };

void func_0019CB90(struct S100 *p, unsigned short i)
{
    p->e[i].a = 535;
    p->e[i].c = 300;
}
