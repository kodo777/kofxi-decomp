#include "symbols.h"

typedef struct { int first; char pad[0x94]; } Ent98d;
extern Ent98d g_9bbd74[];

/* FUN_0018da50 0x18DA50, 64 bytes */
int FUN_0018da50(unsigned short a)
{
    return g_9bbd74[g_charSlot[a]].first;
}
