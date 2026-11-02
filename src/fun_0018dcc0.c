#include "symbols.h"

extern int FUN_0018dc20(unsigned short a);
extern int FUN_0018dc70(void);

/* fun_0018dcc0 0x18DCC0, 96 bytes */
int FUN_0018dcc0(unsigned char a, unsigned char b)
{
    int base;
    if (a == 0xFF) {
        base = FUN_0018dc70();
    } else {
        base = FUN_0018dc20(a);
    }
    if (base != 0) {
        return base + *(unsigned short *)(base + b * 2);
    }
    return 0;
}
