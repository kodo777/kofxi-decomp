#include "symbols.h"

extern char s_3dcdb8[];
extern unsigned short g_415cf8;

/* snd_adxErrorCallback 0x14A9C0, 64 bytes */
/* desc: Callback registered during sound init that prints a SOUND message and counts the error. */
void snd_adxErrorCallback(void)
{
    debug_printf(s_3dcdb8);
    g_415cf8 += 1;
}
