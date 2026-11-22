/* NON-MATCHING best attempt: best 99.5%: 'register unsigned char x,y' declared at top + assign in condition 'if ((x = b[30]) != 0)' fixed the andi 0xff and y-in-a2 (88.6 -> 99.5%); only left: 'and' operand order in the two else branches (target and v0,v1(a[1001]),v0) - next try 'a[1001] & x' / 'a[1001] & y' there */
#include "symbols.h"

/* FUN_00167a00 0x167A00, 176 bytes */
int FUN_00167a00(unsigned char *a, unsigned char *b)
{
    register unsigned char x;
    register unsigned char y;
    if ((x = b[30]) != 0) {
        if (*(unsigned short *)(b + 14) & 0x80) {
            if (x == (x & a[1001])) return 0;
        } else {
            if (x & a[1001]) return 0;
        }
    }
    if ((y = b[31]) != 0) {
        if (*(unsigned short *)(b + 14) & 0x200) {
            if (y != (y & a[1001])) return 0;
        } else {
            if (!(y & a[1001])) return 0;
        }
    }
    return 1;
}
