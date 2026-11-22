#include "symbols.h"

extern void FUN_0019eda0(int);
extern void FUN_0019ee70(int);
extern void FUN_001a0be0(int);

/* FUN_0019eb30 0x19EB30, 208 bytes */
void FUN_0019eb30(int side)
{
    int s = side & 0xFF;
    int bit;
    g_sides[s].b0a = 0;
    bit = 1 << s;
    g_9bdb10 &= ~bit;
    g_9bdb00 |= bit;
    FUN_0019eda0(side);
    FUN_0019ee70(side);
    g_9bda78 = 0;
    g_9bda7a = 59;
    FUN_001a0be0(side);
    g_9bdaf0 |= bit << 2;
}
