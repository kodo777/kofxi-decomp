/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_getAnimAttrType FUN_00164b90_shared_h
#include "symbols.h"
#undef actor_getAnimAttrType

extern unsigned char actor_getAnimAttrType();

/* actor_getMoveCancelClass 0x167E00, 352 bytes */
/* desc: Compares the attribute types of the current and next move and returns the kind of cancel between them as 1, 2, 4 or 0. */
unsigned char actor_getMoveCancelClass(unsigned short a, int b, int c, int d, unsigned int e)
{
    unsigned char r = 0;
    unsigned short t1, t2;
    t1 = actor_getAnimAttrType(a, b, c) & 0xf0;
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
        case 0x50:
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
