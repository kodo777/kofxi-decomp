#include "symbols.h"

typedef struct Slot {
    char f0;
    char pad0[3];
    int f4;
    char pad[0x4178];
} Slot;

extern Slot g_slots[14];
extern unsigned char g_415d18;
void FUN_001b9280(int a);
void FUN_0014ca70(int a);

/* fun_0014d180 0x14D180, 112 bytes */
void FUN_0014d180(void)
{
    int i = 0;
    do {
        FUN_001b9280(g_slots[i & 0xff].f4);
        FUN_0014ca70(i);
        i = (i + 1) & 0xff;
    } while (i < 6);
    g_415d18 = 0;
}
