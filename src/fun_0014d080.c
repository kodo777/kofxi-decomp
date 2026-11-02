#include "symbols.h"

typedef struct Slot {
    char f0;
    char pad0[3];
    int f4;
    char pad[0x4178];
} Slot;

extern Slot g_slots[14];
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
