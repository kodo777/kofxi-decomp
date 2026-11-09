/* NON-MATCHING best attempt: best 44.1%: nested switch on t1/t2 (unsigned short) with unsigned char r; target switch cases are compared in a different order (0x60,0x50,0x40,0x30,0x20,0x10,0 linear) and t1 is held in s2 reused from param; tried int/short temps, param reuse, long r */
#include "symbols.h"

extern unsigned char FUN_00164b90();

/* FUN_00167e00 0x167E00, 352 bytes */
int FUN_00167e00(unsigned short a, int b, int c, int d, unsigned int e)
{
    unsigned char r = 0;
    unsigned short t1, t2;
    t1 = FUN_00164b90(a) & 0xf0;
    t2 = FUN_00164b90(a, b, d) & 0xf0;
    switch (t1) {
    case 0x60:
        switch (t2) {
        case 0x60: r = 2; break;
        case 0x50: r = 1; break;
        }
        break;
    case 0x50:
        switch (t2) {
        case 0x60: r = 2; break;
        case 0x50: r = 1; break;
        }
        break;
    case 0x40:
        switch (t2) {
        case 0x60: r = 1; break;
        case 0x50: r = 1; break;
        case 0x40:
            if (e & 0x10) r = 4;
            else if (e & 0x800000) r = 4;
            break;
        }
        break;
    case 0x30: break;
    case 0x20: break;
    case 0x10: break;
    case 0x0: break;
    }
    return r;
}
