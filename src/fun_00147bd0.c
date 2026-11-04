#include "symbols.h"

extern int FUN_00143850(char *p, unsigned short v);
extern unsigned char g_9bdb62[];

/* FUN_00147bd0 0x147BD0, 112 bytes */
int FUN_00147bd0(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (*(unsigned short *)(g_9bdb62 + ((*(unsigned int *)(b + 0xdc) & 0xc) >> 2) * 0x248) & 1) {
        FUN_00143850(b, v);
    }
    return 1;
}
