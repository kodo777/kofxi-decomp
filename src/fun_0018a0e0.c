#include "symbols.h"

extern unsigned char FUN_00189e50(void);
extern struct { unsigned char v; char pad[0x247]; } g_9bdb54[];

/* FUN_0018a0e0 0x18A0E0, 80 bytes */
unsigned char FUN_0018a0e0(void)
{
    return g_9bdb54[FUN_00189e50()].v;
}
