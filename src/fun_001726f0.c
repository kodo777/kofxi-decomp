#include "symbols.h"
extern void FUN_00172a10(int i);

typedef struct {
    char pad[0x22C];
    unsigned short a22C;
    char pad2[0x22E - 0x22E];
} Slot1726f0;

extern Slot1726f0 D_9B48C0[];

/* FUN_001726f0 0x1726F0, 80 bytes */
void FUN_001726f0(int i)
{
    Slot1726f0 *p = &D_9B48C0[i];
    if (p->a22C == 0) {
        FUN_00172a10(i);
    }
}
