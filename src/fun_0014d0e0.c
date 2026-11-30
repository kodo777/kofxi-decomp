#include "symbols.h"
void FUN_001b9280(int a);
#include "slot.h"

extern unsigned char g_415d18;
void slots_clearEntry(int a);

/* slots_releaseForPause 0x14D0E0, 160 bytes */
/* desc: Releases and clears sound slots 0 to 12 except those holding three kept sound ids, as used by the pause menu. */
void slots_releaseForPause(void)
{
    int i = 0;
    do {
        Slot *s = &g_slots[i & 0xff];
        unsigned int t = s->f4144 & 0xfff;
        if (t != 0x125 && t != 0x126 && t != 0x13e) {
            FUN_001b9280(s->f4);
            slots_clearEntry(i);
        }
        i = (i + 1) & 0xff;
    } while (i < 13);
    g_415d18 = 0;
}
