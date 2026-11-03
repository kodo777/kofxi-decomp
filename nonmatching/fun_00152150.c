/* NON-MATCHING best attempt: best 98.6%: only regalloc differs (ours puts the or/truncate result in v1/a0, target reuses v0); tried unsigned short vs int temps, casts vs &0xffff, separate temp for second call, int-returning externs */
#include "symbols.h"

extern int FUN_00142170(unsigned char *p);
extern int FUN_001421f0(unsigned char *p);

/* fun_00152150 0x152150, 128 bytes */
void FUN_00152150(unsigned char *p)
{
    int a = (unsigned short)FUN_00142170(p);
    int c = (unsigned short)FUN_001421f0(p);
    int b = (unsigned short)(a | c);
    if (!(b & 0xf0)) {
        p[0x274] |= 8;
    }
    if (!(b & 0xf)) {
        p[0x274] |= 0x10;
    }
}
