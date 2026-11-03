#include "symbols.h"

typedef struct {
    unsigned short flags;
    char pad[0x22E - 2];
} Slot1732c0;

extern Slot1732c0 D_9B48C0[];
extern void FUN_001717c0(void);

/* FUN_001732c0 0x1732c0, 112 bytes */
void FUN_001732c0(int i, unsigned short mask)
{
    FUN_001717c0();
    D_9B48C0[i].flags &= ~mask;
}
