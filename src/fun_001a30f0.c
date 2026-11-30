#include "symbols.h"

/* pad_startVibration 0x1A30F0, 64 bytes */
/* desc: Starts a vibration on a port for the given number of frames. */
void pad_startVibration(unsigned char a, unsigned char b)
{
    int off = a * 0xA0;
    *(int *)((char *)&g_9be8e0 + off) = 1;
    *(unsigned short *)((char *)&g_9be8e4 + off) = b;
}
