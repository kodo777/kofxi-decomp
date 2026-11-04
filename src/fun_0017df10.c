#include "symbols.h"

extern unsigned char g_9b4820;
extern void FUN_0017dac0(void *p);

/* FUN_0017df10 0x17DF10, 96 bytes */
void FUN_0017df10(void *arg0)
{
    if (g_9b4820 & 1) {
        unsigned char i = **(unsigned char **)((char *)arg0 + 0x10);
        g_sides[i].h12 |= 1;
        FUN_0017dac0(arg0);
    }
}
