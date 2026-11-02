#include "symbols.h"

extern int FUN_0013d4c0(int a);
extern int FUN_0013d510(int a, int i);
extern void (*g_35dd10[])(int, int, int);

/* FUN_0013cd10 0x13CD10, 112 bytes */
void FUN_0013cd10(int a, int b)
{
    int i = FUN_0013d4c0(a);
    g_35dd10[i](i, FUN_0013d510(a, i), b);
}
