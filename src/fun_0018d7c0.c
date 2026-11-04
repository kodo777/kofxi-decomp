#include "symbols.h"

typedef struct { int first; char pad[0x94]; } Ent98c;
extern Ent98c g_9bbd68[];

/* FUN_0018d7c0 0x18D7C0, 64 bytes */
int FUN_0018d7c0(unsigned short a)
{
    return g_9bbd68[g_charSlot[a]].first;
}
