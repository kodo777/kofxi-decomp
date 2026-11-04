#include "symbols.h"

typedef struct { int a; int b; char pad[144]; } E9bbdb0;
extern E9bbdb0 g_9bbdb0[];

unsigned short *FUN_0018db40(unsigned int flags, unsigned short idx, unsigned char sub) {
    unsigned char k = g_charSlot[idx];
    unsigned short *p;
    unsigned int v;
    if (flags & 0x8300) {
        p = (unsigned short *)g_9bbdb0[k].a;
    }
    if (flags & 0x600C00) {
        p = (unsigned short *)g_9bbdb0[k].b;
    }
    if (flags & 0x1803000) {
        return 0;
    } else if (p) {
        v = p[sub];
        if (v == 0xffff) {
            v = p[0];
        }
        return (unsigned short *)((char *)p + (v & 0xffff));
    } else {
        return 0;
    }
}
