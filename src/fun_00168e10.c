#include "symbols.h"

extern char s_362af0[];
extern int FUN_001684e0(int, char *, int, int);

/* FUN_00168e10 0x168E10, 80 bytes */
unsigned short FUN_00168e10(char *a0)
{
    unsigned short r = 0xffff;
    if (!(*(int *)(a0 + 1172) & 0x400) && !(*(int *)(a0 + 1168) & 2)) {
        r = FUN_001684e0((int)a0, s_362af0, 3, 0);
    }
    return r;
}
