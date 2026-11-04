#include "symbols.h"

typedef struct { int first; char pad[0x94]; } Ent98f;
extern Ent98f g_9bbd94[];

/* FUN_0018ddf0 0x18DDF0, 64 bytes */
int FUN_0018ddf0(unsigned short a)
{
    return g_9bbd94[g_charSlot[a]].first;
}
