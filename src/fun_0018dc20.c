#include "symbols.h"

typedef struct { int first; char pad[0x94]; } Ent98;
extern Ent98 g_9bbdb8[];

/* FUN_0018dc20 0x18DC20, 64 bytes */
int FUN_0018dc20(unsigned short a)
{
    return g_9bbdb8[g_charSlot[a]].first;
}
