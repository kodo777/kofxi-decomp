#include "symbols.h"

typedef struct { unsigned short *first; char pad[0x94]; } Ent98g;
extern Ent98g g_9bbdac[];

/* FUN_0018dad0 0x18DAD0, 112 bytes */
char *FUN_0018dad0(int unused, unsigned short a, unsigned char b)
{
    unsigned short *p = g_9bbdac[g_charSlot[a]].first;
    unsigned short v;
    if (p != 0) {
        v = p[b];
        if (v == 0xFFFF) v = p[0];
        return (char *)p + v;
    }
    return 0;
}
