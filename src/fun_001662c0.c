#include "symbols.h"

extern void actor_clearSlot3B0(void *s, int idx);

/* FUN_001662c0 0x1662C0, 16 bytes */
void FUN_001662c0(char *s)
{
    *(unsigned short *)(s + 0x288) = *(unsigned short *)(s + 0x3D8);
    actor_clearSlot3B0(s, 1);
}
