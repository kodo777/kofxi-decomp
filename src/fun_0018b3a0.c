#include "symbols.h"

extern short (*g_364110[])(int);
extern unsigned char g_9bbb60;

/* FUN_0018b3a0 0x18B3A0, 128 bytes */
int FUN_0018b3a0(int a)
{
    int i;
    for (i = 0; i < 4; i++) {
        short r;
        g_9bbb60 = i;
        r = g_364110[i](a);
        if (r != -1)
            return r;
    }
    return -1;
}
