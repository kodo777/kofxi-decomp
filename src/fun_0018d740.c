#include "symbols.h"

typedef struct { int first; char pad[0x94]; } Ent98;
extern Ent98 g_9bbda8[];

/* FUN_0018d740 0x18D740, 64 bytes */
int FUN_0018d740(unsigned short a)
{
    return g_9bbda8[g_charSlot[a]].first;
}
