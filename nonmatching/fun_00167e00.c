/* NON-MATCHING best attempt: best 86.1% (was 44.1%): CW emits switch compares in REVERSE source order, so cases must be written ascending (0,0x10..0x60; inner 0x40,0x50,0x60) -> 80.7%; long r (daddiu s0) + (e&0x10)||(e&0x800000) -> 86.1%. Left: return needs no dsll32/dsra32 (try long return type or r long with cast), and inner switch of t1==0x40 has case 0x50 as its own 's0=1; b end' block after the 0x40 body while case 0x60 is beql-to-end (try case order/fallthrough variants) */
#include "symbols.h"

extern unsigned char FUN_00164b90();

/* FUN_00167e00 0x167E00, 352 bytes */
int FUN_00167e00(unsigned short a, int b, int c, int d, unsigned int e)
{
    long r = 0;
    unsigned short t1, t2;
    t1 = FUN_00164b90(a) & 0xf0;
    t2 = FUN_00164b90(a, b, d) & 0xf0;
    switch (t1) {
    case 0x0: break;
    case 0x10: break;
    case 0x20: break;
    case 0x30: break;
    case 0x40:
        switch (t2) {
        case 0x40:
            if ((e & 0x10) || (e & 0x800000)) r = 4;
            break;
        case 0x50: r = 1; break;
        case 0x60: r = 1; break;
        }
        break;
    case 0x50:
        switch (t2) {
        case 0x50: r = 1; break;
        case 0x60: r = 2; break;
        }
        break;
    case 0x60:
        switch (t2) {
        case 0x50: r = 1; break;
        case 0x60: r = 2; break;
        }
        break;
    }
    return r;
}
