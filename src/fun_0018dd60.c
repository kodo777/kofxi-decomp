#include "symbols.h"

typedef struct { int first; char pad[0x94]; } Ent98e;
extern Ent98e g_9bbd70[];

/* FUN_0018dd60 0x18DD60, 64 bytes */
int FUN_0018dd60(unsigned short a)
{
    return g_9bbd70[g_charSlot[a]].first;
}
