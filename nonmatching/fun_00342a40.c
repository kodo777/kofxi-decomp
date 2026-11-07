/* NON-MATCHING best attempt: best 97.3%: target does move s0,a1 (raw) then andi a1,s0,0xff after the first beqz; ours swaps s0/a1 roles or drops the move. Tried u8/int param, r/b local order, int r vs u8 r */
#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* FUN_00342a40 0x342A40, 176 bytes */
unsigned char FUN_00342a40(unsigned char *p, unsigned char a, unsigned short f)
{
    int r = a;
    int b = r & 0xff;
    if (f & 0x10) {
        r = p[b * 4];
    } else if (f & 0x40) {
        r = p[b * 4 + 1];
    }
    if (f & 0x20) {
        r = p[(r & 0xff) * 4 + 2];
    } else if (f & 0x80) {
        r = p[(r & 0xff) * 4 + 3];
    }
    if ((r & 0xff) != b) {
        FUN_0014e3f0(0x125, 0);
    }
    return r;
}
