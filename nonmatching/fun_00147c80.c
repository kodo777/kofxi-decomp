/* NON-MATCHING best attempt: best 95.4%: regs r/one/m match (s3/s2/s1) but o/v0/v2 order differs (o s0 vs s4), r/one need daddiu (ushort type made m fold to constant 'daddiu s1,0x2' instead of ori+andi, and tried r=one=m=0 chain worse), 600 vs 608 bytes */
#include "symbols.h"

extern char *FUN_00142270(int a);
extern void FUN_00143850(char *a, unsigned short b);
extern int FUN_00164b90(unsigned short a, unsigned char b, unsigned short c);

/* FUN_00147c80 0x147c80, 608 bytes */
int FUN_00147c80(unsigned short *p, int b)
{
    unsigned short v0 = p[0];
    unsigned short v1 = p[1];
    unsigned short v2 = p[2];
    unsigned short f = p[3];
    int r = 0;
    int one = 0;
    int m = 0;
    char *o = FUN_00142270(b);
    unsigned uf = f;

    if (uf < 2) {
        r = 1;
    } else {
        if (uf & 1) one = 1;
        if (uf & 2) {
            if (!(*(int *)(o + 0x494) & 1)) {
                if (!(FUN_00164b90(*(unsigned short *)(o + 0xea), *(unsigned char *)(o + 0xf7), *(unsigned short *)(o + 0xec)) & 0xff))
                    m = (m | 2) & 0xffff;
            }
        }
        if (uf & 4) {
            if (*(int *)(o + 0x494) & 1) {
                m = (m | 4) & 0xffff;
                r = 1;
            }
        }
        if (uf & 8) {
            if (!(*(int *)(o + 0x494) & 1)) {
                if ((FUN_00164b90(*(unsigned short *)(o + 0xea), *(unsigned char *)(o + 0xf7), *(unsigned short *)(o + 0xec)) & 0xff) == 0x50)
                    m = (m | 8) & 0xffff;
            }
        }
        if (uf & 0x10) {
            if (!(*(int *)(o + 0x494) & 1)) {
                if ((FUN_00164b90(*(unsigned short *)(o + 0xea), *(unsigned char *)(o + 0xf7), *(unsigned short *)(o + 0xec)) & 0xff) == 0x30)
                    m = (m | 0x10) & 0xffff;
            }
        }
        if (uf & 0x20) {
            if (!(*(int *)(o + 0x494) & 1)) {
                if ((FUN_00164b90(*(unsigned short *)(o + 0xea), *(unsigned char *)(o + 0xf7), *(unsigned short *)(o + 0xec)) & 0xff) == 0x40)
                    m = (m | 0x20) & 0xffff;
            }
        }
        if (one) {
            if ((((m & 0xffff) | 1) & 0xffff) == uf)
                r = 1;
        } else {
            if ((m & 0xffff) & uf)
                r = 1;
        }
    }
    if (r) {
        if (*(int *)(o + 0x490) & 0x2000) {
            FUN_00143850(o, v2);
        } else if (*(int *)(o + 0x48c) & 8) {
            FUN_00143850(o, v1);
        } else {
            FUN_00143850(o, v0);
        }
    }
    return 4;
}
