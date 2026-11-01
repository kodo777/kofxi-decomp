#include "symbols.h"

extern char s_362c40[];
extern int FUN_001684e0(int, char *, int, int);

/* FUN_00169f60 0x169F60, 64 bytes */
unsigned short FUN_00169f60(int a0)
{
    unsigned short r = 0xffff;
    if (*(unsigned int *)(a0 + 0x494) & 1) {
        r = FUN_001684e0(a0, s_362c40, 4, 0);
    }
    return r;
}
