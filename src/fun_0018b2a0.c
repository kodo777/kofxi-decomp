#include "symbols.h"

extern short (*g_3640f0[])(int);
extern unsigned char g_9bbb60;

/* FUN_0018b2a0 0x18B2A0, 128 bytes */
int FUN_0018b2a0(int a)
{
    int i;
    for (i = 0; i < 4; i++) {
        short r;
        g_9bbb60 = i;
        r = g_3640f0[i](a);
        if (r != -1)
            return r;
    }
    return -1;
}
