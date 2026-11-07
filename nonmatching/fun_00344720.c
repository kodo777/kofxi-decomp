/* NON-MATCHING best attempt: best 90.7%: only delay-slot scheduling of addiu a2,s2,0x40 vs jal in last call differs; tried masking order, temps, return, b+=16 */
#include "symbols.h"

extern int FUN_0020a360(int p);
extern void FUN_0020db00(int a, int b, int c);
extern void FUN_0020dda0(int a, int b, int c);
extern void FUN_0020dee0(int a, int b, int c, int d);

/* FUN_00344720 0x344720, 176 bytes */
void FUN_00344720(int a, int b, int c)
{
    int n = FUN_0020a360(c);
    if (n < 17) {
        FUN_0020db00(a & 0xFFFF, b & 0xFFFF, c);
    } else if (n < 33) {
        FUN_0020dda0(a & 0xFFFF, b & 0xFFFF, c);
    } else {
        b &= 0xFFFF;
        a &= 0xFFFF;
        FUN_0020dee0(a, b, c, 32);
        FUN_0020dda0(a, b + 16, c + 64);
    }
}
