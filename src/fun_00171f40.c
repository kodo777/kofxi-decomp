#include "symbols.h"

typedef struct {
    char pad0[0x1A];
    unsigned short head;
    char pad1[2];
    struct { unsigned char v; char p[3]; } e[64];
    char pad2[0x22E - 0x1E - 256];
} Slot171f40;

extern Slot171f40 D_9B48C0[];
extern void FUN_001717c0();

/* FUN_00171f40 0x171F40, 176 bytes */
unsigned short FUN_00171f40(int i)
{
    Slot171f40 *p;
    unsigned short n;
    int v;
    int z;

    FUN_001717c0();
    p = &D_9B48C0[i];
    for (n = 0; n < 64; n++) {
        v = p->e[(unsigned short)((p->head - n + 64) % 64)].v;
        z = (v != 0) ^ 1;
        if (z)
            continue;
        return v;
    }
    return 0;
}
