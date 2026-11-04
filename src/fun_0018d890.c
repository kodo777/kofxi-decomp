#include "symbols.h"

typedef struct {
    int a;
    char rest[152 - 4];
} MoveEnt;

extern MoveEnt g_moveTbl[], g_moveTblB[], g_moveTblC[];

/* FUN_0018d890 0x18D890, 208 bytes */
int FUN_0018d890(unsigned short idx, unsigned int flags)
{
    int r;
    unsigned char i = g_charSlot[idx];
    if (flags & 0x8300) {
        r = g_moveTbl[i].a;
    } else if (flags & 0x600C00) {
        r = g_moveTblB[i].a;
    } else if (flags & 0x1803000) {
        r = g_moveTblC[i].a;
    }
    return r;
}
