#include "symbols.h"

extern unsigned char g_9bdc9d[];
extern unsigned char g_9bdb51[];
extern struct { unsigned v : 24; unsigned pad : 8; } D_364120[];

/* FUN_0018b5f0 0x18B5F0, 464 bytes */
unsigned char FUN_0018b5f0(int s)
{
    unsigned char *p;
    unsigned v;
    unsigned char idx;
    unsigned char r;

    if (g_92f35a == 0) {
        p = g_9bdc9d + s * 0x248;
        idx = p[(g_9bdb51[s * 0x248] & 0xf) << 5];
    } else {
        idx = g_9bdc9d[s * 0x248];
    }
    v = D_364120[idx].v;
    if (v == 0x1) r = 0;
    else if (v == 0x2) r = 1;
    else if (v == 0x4) r = 2;
    else if (v == 0x8) r = 3;
    else if (v == 0x10) r = 4;
    else if (v == 0x20) r = 5;
    else if (v == 0x40) r = 6;
    else if (v == 0x80) r = 7;
    else if (v == 0x100) r = 8;
    else if (v == 0x200) r = 9;
    else if (v == 0x400) r = 10;
    else if (v == 0x400) r = 10;
    else if (v == 0x800) r = 11;
    else if (v == 0x1000) r = 12;
    else if (v == 0x2000) r = 13;
    else if (v == 0x4000) r = 14;
    else if (v == 0x8000) r = 15;
    else if (v == 0x10000) r = 16;
    else if (v == 0x20000) r = 17;
    return r;
}
