#include "symbols.h"

extern void FUN_001732c0(int a, int b);

/* FUN_0019cc00 0x19CC00, 64 bytes */
void FUN_0019cc00(char *p)
{
    FUN_001732c0((*(unsigned *)(p + 0xdc) & 0xc) >> 2, 2);
}

struct E8 { short a, b, c, d; };
struct S100 { char pad[0x100]; struct E8 e[1]; };

void func_0019CC20(struct S100 *p, unsigned short i)
{
    p->e[i].a = 535;
    p->e[i].c = 300;
}
