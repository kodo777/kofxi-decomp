#include "symbols.h"

extern void FUN_002039e0(unsigned char *a, unsigned char *b, unsigned char *c, int d, int e);
extern void FUN_00203ba0(int a, int b, int c, int d, int e);

/* fun_00205800 0x205800, 96 bytes */
void FUN_00205800(int arg0, int arg1)
{
    unsigned char r, g, b;

    FUN_002039e0(&r, &g, &b, arg0, arg1);
    FUN_00203ba0(r, g, b, arg0, arg1);
}
