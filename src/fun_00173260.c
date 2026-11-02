#include "symbols.h"

typedef struct {
    unsigned short flags;
    char pad[0x22E - 2];
} Slot173260;

extern Slot173260 D_9B48C0[];
extern void FUN_001717c0(void);

/* FUN_00173260 0x173260, 96 bytes */
void FUN_00173260(int i, unsigned short mask)
{
    FUN_001717c0();
    D_9B48C0[i].flags |= mask;
}
