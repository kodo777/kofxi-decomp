#include "symbols.h"

extern short (*g_364090[])(int);
extern unsigned char g_9bbb60;

/* FUN_0018b0f0 0x18B0F0, 128 bytes */
int FUN_0018b0f0(int a)
{
    int i;
    for (i = 0; i < 4; i++) {
        short r;
        g_9bbb60 = i;
        r = g_364090[i](a);
        if (r != -1)
            return r;
    }
    return -1;
}
