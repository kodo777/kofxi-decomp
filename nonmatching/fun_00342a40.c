/* NON-MATCHING best attempt: best 97.3%: target does move s0,a1 (raw) then andi a1,s0,0xff after the first beqz; ours folds to andi s0,a1,0xff (one insn short). Tried u8/int param, r/b local order, int r vs u8 r, all-u8 r/b (r=a;b=r), using param a directly as b */
#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* FUN_00342a40 0x342A40, 176 bytes */
unsigned char FUN_00342a40(unsigned char *p, unsigned char a, unsigned short f)
{
    unsigned char r = a;
    if (f & 0x10) {
        r = p[a * 4];
    } else if (f & 0x40) {
        r = p[a * 4 + 1];
    }
    if (f & 0x20) {
        r = p[r * 4 + 2];
    } else if (f & 0x80) {
        r = p[r * 4 + 3];
    }
    if (r != a) {
        FUN_0014e3f0(0x125, 0);
    }
    return r;
}
