#include "symbols.h"

extern short (*g_3640a0[])(int);
extern unsigned char g_9bbb60;

/* FUN_0018b170 0x18B170, 128 bytes */
int FUN_0018b170(int a)
{
    int i;
    for (i = 0; i < 6; i++) {
        short r;
        g_9bbb60 = i;
        r = g_3640a0[i](a);
        if (r != -1)
            return r;
    }
    return -1;
}
