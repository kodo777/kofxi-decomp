#include "symbols.h"

typedef struct { unsigned short a; char pad[0x18]; unsigned short b; } S1677c0;
extern unsigned short FUN_00164c60(int, int, int);

/* FUN_001677c0 0x1677C0, 64 bytes */
int FUN_001677c0(int a0, S1677c0 *p)
{
    p->b = FUN_00164c60(a0, p->a, 0);
    return p->b != 0;
}
