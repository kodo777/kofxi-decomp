#include "symbols.h"

extern unsigned char g_9bac60[];
extern int g_9baf70[][3];

/* result_cmdSetResFlag4 0x17A4A0, 96 bytes */
/* desc: Script command that sets flag bit 2 (value 4) on the operand's resource if it is neither finished nor loaded. */
void *result_cmdSetResFlag4(short *p)
{
    int idx = p[1] - 1;
    if (!(g_9bac60[idx] & 0x20) && g_9baf70[idx][0] == 0) {
        g_9bac60[idx] |= 4;
    }
    return p + 2;
}
