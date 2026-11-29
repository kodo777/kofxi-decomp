/* NON-MATCHING best attempt: best 88.7% (was 86.1%): long RETURN type removes the dsll32/dsra32 tail (r long already); 1L constants + default: in 0x40 inner switch -> 88.7%. opt_repositioncode pragma made it worse (82.5%). Left: s0 constants are addiu not daddiu (target daddiu: try long long r, or (long) casts, or r declared after t1/t2), and 0x40 inner case 0x50 must be its own 's0=1; b end' block after the 0x40 body (target beq v0,a0 + nop) while 0x60 stays beql: try case 0x50 body with two statements/goto, or if-chain for that inner switch */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_getAnimAttrType FUN_00164b90_shared_h
#include "symbols.h"
#undef actor_getAnimAttrType

extern unsigned char actor_getAnimAttrType();

/* FUN_00167e00 0x167E00, 352 bytes */
long FUN_00167e00(unsigned short a, int b, int c, int d, unsigned int e)
{
    long r = 0;
    unsigned short t1, t2;
    t1 = actor_getAnimAttrType(a) & 0xf0;
    t2 = actor_getAnimAttrType(a, b, d) & 0xf0;
    switch (t1) {
    case 0x0: break;
    case 0x10: break;
    case 0x20: break;
    case 0x30: break;
    case 0x40:
        switch (t2) {
        case 0x40:
            if ((e & 0x10) || (e & 0x800000)) r = 4L;
            break;
        case 0x50: r = 1L; break;
        case 0x60: r = 1L; break;
        default: break;
        }
        break;
    case 0x50:
        switch (t2) {
        case 0x50: r = 1L; break;
        case 0x60: r = 2L; break;
        }
        break;
    case 0x60:
        switch (t2) {
        case 0x50: r = 1L; break;
        case 0x60: r = 2L; break;
        }
        break;
    }
    return r;
}
