#include "symbols.h"

typedef struct { int first; char pad[0x94]; } Ent98b;
extern Ent98b g_9bbd6c[];

/* FUN_0018d780 0x18D780, 64 bytes */
int FUN_0018d780(unsigned short a)
{
    return g_9bbd6c[g_charSlot[a]].first;
}
