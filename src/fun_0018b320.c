#include "symbols.h"

extern short (*g_364100[])(int);
extern unsigned char g_9bbb60;

/* FUN_0018b320 0x18B320, 128 bytes */
int FUN_0018b320(int a)
{
    int i;
    for (i = 0; i < 4; i++) {
        short r;
        g_9bbb60 = i;
        r = g_364100[i](a);
        if (r != -1)
            return r;
    }
    return -1;
}
