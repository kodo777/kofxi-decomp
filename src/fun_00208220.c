#include "symbols.h"

typedef struct { unsigned short f; char pad[10]; } E9bea26;
extern E9bea26 g_9bea26[];

int FUN_00208220(void)
{
    unsigned short f = g_9bea26[g_9e9480].f;

    if (f & 0x10) return 0;
    if (f & 0x40) return 1;
    if (f & 0x80) return 2;
    if (f & 0x20) return 3;
    return -1;
}
