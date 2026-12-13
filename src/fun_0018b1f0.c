#include "symbols.h"

extern short (*g_3640c0[])(int);
extern short (*g_3640e0[])(int);
extern unsigned char g_9bbb60;
extern unsigned short cam_outcode(int p);

/* actor_pickPartnerAnim 0x18B1F0, 176 bytes */
/* desc: Tries a table of partner checks and returns the first animation id that is not -1. */
int actor_pickPartnerAnim(int a)
{
    int i;
    int n;
    short (**tbl)(int);
    if (cam_outcode(a)) {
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
