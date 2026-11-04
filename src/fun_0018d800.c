#include "symbols.h"

typedef struct { char *first; char pad[0x94]; } Ent98c;
extern Ent98c g_9bbd90[];

/* FUN_0018d800 0x18D800, 80 bytes */
char *FUN_0018d800(unsigned short a, unsigned char b)
{
    char *p = g_9bbd90[g_charSlot[a]].first;
    return p + *(unsigned short *)(p + b * 2);
}
