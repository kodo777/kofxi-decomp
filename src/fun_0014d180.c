#include "symbols.h"
void FUN_001b9280(int a);
#include "slot.h"

extern unsigned char g_415d18;
void slots_clearEntry(int a);

/* fun_0014d180 0x14D180, 112 bytes */
/* desc: stops and clears slots 0..5 */
void slots_releaseFirstSix(void)
{
    int i = 0;
    do {
        FUN_001b9280(g_slots[i & 0xff].f4);
        slots_clearEntry(i);
        i = (i + 1) & 0xff;
    } while (i < 6);
    g_415d18 = 0;
}
