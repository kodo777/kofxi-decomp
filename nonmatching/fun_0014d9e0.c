/* NON-MATCHING best attempt: best 66.5%: compiler constant-folds c=42+{0,1,2} into li per case; target keeps a1=42 live and does addiu a1,1/2 + andi (inlined helper?). tried switch, if-chain, int/uchar temps, masks */
#include "symbols.h"

/* FUN_0014d9e0 0x14D9E0, 96 bytes */
unsigned FUN_0014d9e0(unsigned a)
{
    unsigned char c = 42;
    switch ((unsigned char)a) {
    case 4: c = c + 2; break;
    case 3: c = c + 1; break;
    case 2: break;
    }
    return (a & ~0xFFF) | (c | 0x200);
}
