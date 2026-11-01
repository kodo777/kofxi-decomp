#include "symbols.h"

extern unsigned char g_35e068;
extern unsigned char g_35e350[];
void FUN_0014cb80(int id);

/* FUN_0014caf0 0x14CAF0, 48 bytes */
void FUN_0014caf0(int a)
{
    a &= 0x3F;
    g_35e068 = a;
    FUN_0014cb80(g_35e350[a] | 0x400);
}
