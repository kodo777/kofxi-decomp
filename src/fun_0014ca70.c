#include "symbols.h"
#include "slot.h"


/* slots_clearEntry 0x14CA70, 128 bytes */
/* desc: zeroes the state fields of one g_slots entry */
void slots_clearEntry(unsigned char a)
{
    g_slots[a].f0 = 0;
    g_slots[a].f4140 = 0;
    g_slots[a].f4144 = 0;
    g_slots[a].f4148 = 0;
    g_slots[a].f4158 = 0;
    g_slots[a].f4155 = 0;
}
