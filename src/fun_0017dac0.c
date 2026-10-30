#include "symbols.h"

/* FUN_0017dac0 0x17DAC0, 64 bytes */
void FUN_0017dac0(void *p)
{
    unsigned char *e = &g_9bb830[**(unsigned char **)((char *)p + 0x10)];
    if (!(*e & 0x80)) {
        *e = *e + 1;
        *e |= 0x80;
    }
}
