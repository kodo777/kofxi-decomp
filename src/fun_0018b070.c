#include "symbols.h"

extern short (*g_364080[])(int);
extern unsigned char g_9bbb60;

/* FUN_0018b070 0x18B070, 128 bytes */
int FUN_0018b070(int a)
{
    int i;
    for (i = 0; i < 4; i++) {
        short r;
        g_9bbb60 = i;
        r = g_364080[i](a);
        if (r != -1)
            return r;
    }
    return -1;
}
