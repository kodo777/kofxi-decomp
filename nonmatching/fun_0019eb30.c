/* NON-MATCHING best attempt: best 81.7%: same instruction count; only register numbering (s in a1 vs a2, mask a2 vs a3) and mul-chain scheduling differ. Tried int/unsigned char/unsigned int locals, pointer temp, explicit masks, local order */
#include "symbols.h"

extern void FUN_0019eda0();
extern void FUN_0019ee70(int);
extern void FUN_001a0be0(int);

/* FUN_0019eb30 0x19EB30, 208 bytes */
void FUN_0019eb30(int side)
{
    int s = side & 0xFF;
    int bit = 1 << s;
    g_9bdb5a[s * 0x248] = 0;
    g_9bdb10 &= ~bit;
    g_9bdb00 |= bit;
    FUN_0019eda0();
    FUN_0019ee70(side);
    g_9bda78 = 0;
    g_9bda7a = 59;
    FUN_001a0be0(side);
    g_9bdaf0 |= bit << 2;
}
