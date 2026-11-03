#include "symbols.h"

extern void FUN_002039e0(unsigned char *a, unsigned char *b, unsigned char *c, int d, int e);
extern void FUN_00203ba0(int a, int b, int c, int d, int e);

/* fun_00205750 0x205750, 112 bytes */
void FUN_00205750(int arg0)
{
    unsigned char r, g, b;
    int i;

    for (i = 1; i < 16; i++) {
        FUN_002039e0(&r, &g, &b, arg0, i);
        FUN_00203ba0(r, g, b, arg0, i);
    }
}
