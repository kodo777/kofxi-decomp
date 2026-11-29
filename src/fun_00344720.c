#define FUN_0020db00 FUN_0020db00_symbols_h
#define FUN_00344720 FUN_00344720_symbols_h
#include "symbols.h"
extern void FUN_0020dee0(int a, int b, unsigned short *c, int d);
#undef FUN_0020db00
#undef FUN_00344720

extern int FUN_0020a360(unsigned short *p);
extern void FUN_0020db00(int a, int b, unsigned short *c);
extern void FUN_0020dda0(int a, int b, unsigned short *c);

/* FUN_00344720 0x344720, 176 bytes */
void FUN_00344720(int a, int b, unsigned short *c)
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
        FUN_0020dda0(a, b + 16, c + 32);
    }
}
