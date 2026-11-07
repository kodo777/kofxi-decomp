#include "symbols.h"

extern short (*g_3640c0[])(int);
extern short (*g_3640e0[])(int);
extern unsigned char g_9bbb60;
extern unsigned short cam_outcode();

/* FUN_0018b1f0 0x18B1F0, 176 bytes */
int FUN_0018b1f0(int a)
{
    int i;
    int n;
    short (**tbl)(int);
    if (cam_outcode()) {
        tbl = g_3640e0;
        n = 4;
    } else {
        tbl = g_3640c0;
        n = 6;
    }
    for (i = 0; i < n; i++, tbl++) {
        short r;
        g_9bbb60 = i;
        r = (*tbl)(a);
        if (r != -1)
            return r;
    }
    return -1;
}
