#include "symbols.h"

typedef struct { unsigned short *first; char pad[0x94]; } Ent98f;
extern Ent98f g_9bbd7c[], g_9bbd84[], g_9bbd8c[];

/* FUN_0018d960 0x18D960, 240 bytes */
unsigned short *FUN_0018d960(unsigned int flags, unsigned short a, unsigned char b, unsigned short *p)
{
    unsigned char i = g_charSlot[a];
    unsigned short v;
    if (flags & 0x8300) {
        p = g_9bbd7c[i].first;
    }
    if (flags & 0x600C00) {
        p = g_9bbd84[i].first;
    }
    if (flags & 0x1803000) {
        p = g_9bbd8c[i].first;
    }
    v = p[b];
    if (v == 0xffff) {
        v = p[0];
    }
    return (unsigned short *)((char *)p + v);
}
