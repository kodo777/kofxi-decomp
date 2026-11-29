#include "symbols.h"
void FUN_001b9280(int a);
void FUN_001bb010(int a, int b);
#include "slot.h"

extern unsigned char g_415d18;
extern int g_87eae0;
extern unsigned char g_87ead8;
extern int g_8fe4c0;
void slots_clearEntry(int a);

/* slots_releaseAll 0x14D1F0, 176 bytes */
void slots_releaseAll(void)
{
    int i;
    Slot *s = g_slots;
    for (i = 0; i < 14; i++, s++) {
        int t = s->f4144 & 0xFFF;
        if (t != 0x125 && t != 0x126 && t != 0x13E) {
            FUN_001b9280(s->f4);
            slots_clearEntry(i & 0xFF);
        }
    }
    g_415d18 = 0;
    FUN_001b9280(g_87eae0);
    g_87ead8 = 0;
    FUN_001bb010(g_8fe4c0, 1);
}
