#include "symbols.h"

extern void actor_clearSlot3B0(void *s, int idx);

/* actor_takeCmdSlot1Move 0x1662C0, 16 bytes */
/* desc: Queues the move held in the second command slot and clears that slot. */
void actor_takeCmdSlot1Move(char *s)
{
    *(unsigned short *)(s + 0x288) = *(unsigned short *)(s + 0x3D8);
    actor_clearSlot3B0(s, 1);
}
