#include "symbols.h"
#include "slot.h"

void FUN_001b9280(int a);

/* fun_0014d080 0x14D080, 96 bytes */
void FUN_0014d080(int a, int b)
{
    int i = b & 0xff;
    if (i < 17) {
        FUN_001b9280(g_slots[i].f4);
        g_slots[i].f0 = 0;
    }
}
