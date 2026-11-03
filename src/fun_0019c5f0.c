#include "symbols.h"

typedef struct E19c5f0 { short x; short pad; short y; short pad2; } E19c5f0;
typedef struct S19c5f0 {
    char pad0[0xF7];
    unsigned char f7;
    char pad1[0x100 - 0xF8];
    E19c5f0 e[1];
    char pad2[0x498 - 0x108];
    int flags;
} S19c5f0;

/* FUN_0019c5f0 0x19C5F0, 64 bytes */
void FUN_0019c5f0(S19c5f0 *p, unsigned short idx)
{
    p->e[idx].x = 0x243;
    p->e[idx].y = 0x1E0;
    p->f7 = 1;
    p->flags |= 0x40;
}
