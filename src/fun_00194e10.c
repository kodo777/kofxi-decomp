#include "symbols.h"

typedef int (*Fn194)(int, int, int);
extern unsigned char D_365BC0[];
extern Fn194 D_365EA0[];

short FUN_00194e10(int a, int b, int c)
{
    return D_365EA0[D_365BC0[(unsigned char)c]](a, b, c);
}
