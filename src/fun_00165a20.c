#include "symbols.h"

extern int FUN_00165af0(void *, int);

/* FUN_00165a20 0x165A20, 208 bytes */
short FUN_00165a20(char *a)
{
    int r;
    unsigned char b;

    if (*(int *)(a + 0x49c) & 0x08000100) {
        return -1;
    }
    if (*(int *)(a + 0x494) & 1) {
        return -1;
    }
    *(unsigned short *)(a + 0x288) = 0xffff;
    b = 0;
    if (*(int *)(a + 0x490) & 0x2000) {
        b = 1;
    }
    r = -1;
    if (*(unsigned char *)(a + 0x281) & 0x10) {
        r = FUN_00165af0(a, (unsigned char)(b + 2));
    }
    if (r == -1) {
        r = FUN_00165af0(a, b);
    }
    if (r < 0) {
        r = -1;
    }
    return r;
}
