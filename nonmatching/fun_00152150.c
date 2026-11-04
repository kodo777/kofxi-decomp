/* NON-MATCHING best attempt: best 98.6%: only regalloc differs (ours puts the or/truncate result in v1/a0, target reuses v0); tried unsigned short vs int temps, casts vs &0xffff, separate temp for second call, int-returning externs */
#include "symbols.h"

extern int stage_outcode(unsigned char *p);
extern int cam_outcode(unsigned char *p);

/* fun_00152150 0x152150, 128 bytes */
void FUN_00152150(unsigned char *p)
{
    int a = (unsigned short)stage_outcode(p);
    int c = (unsigned short)cam_outcode(p);
    int b = (unsigned short)(a | c);
    if (!(b & 0xf0)) {
        p[0x274] |= 8;
    }
    if (!(b & 0xf)) {
        p[0x274] |= 0x10;
    }
}
