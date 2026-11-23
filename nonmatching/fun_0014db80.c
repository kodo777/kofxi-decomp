/* NON-MATCHING best attempt: best 95.5%: switch with cases in reverse source order (case 2, case 1, case 0) fixes the compare/body layout (68.3% -> 95.5%); remaining: ours masks the d2a0 result (andi v1,v0) before addu and re-masks t (andi v0,s2) before the beqz, target uses raw v0 / s2. Tried: split decls + r = r + f() (worse, r lands in a0, frame 0x30) */
#include "symbols.h"

extern int FUN_0014d580(short *p);
extern int FUN_0014d2a0(unsigned short *p);

/* FUN_0014db80 0x14DB80, 208 bytes */
unsigned int FUN_0014db80(unsigned int a, void **pp)
{
    unsigned char t = FUN_0014d580((short *)*pp);
    unsigned char r = 0;
    r += FUN_0014d2a0((unsigned short *)*pp);
    if (t != 0) {
        t = t - 1;
    }
    switch (t) {
    case 2:
        r += (unsigned char)(t * 5 + 3);
        break;
    case 1:
        r += (unsigned char)(t * 5);
        break;
    case 0:
        break;
    }
    return (a & ~0xFFF) | (r | 0x600);
}
