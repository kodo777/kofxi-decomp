/* NON-MATCHING best attempt: best 95.7%: target keeps 4 saved regs (s0=side, s1=separate andi copy as index, s2=ret, s3=p, frame 0x100); ours merges s/i (3 regs, 0xf0). Tried i/j copies, unsigned char/int s, u8-returning callee, if/else swap (matched beqzl), r=-1 first; retry (opus): unsigned char s + i=s + direct s compare (95.7), switch(s) case 0/4 (94.1, worse), int s + (unsigned char)s casts (95.7). Next: permuter, or inline helper with u8 param. Data arrays 0x363db0-0x363e60 need --rodata (.data). */
#include "symbols.h"

extern int actor_getSide(int a);
extern unsigned char FUN_00183930(void *a, int b);
extern unsigned int FUN_00183ad0(void *a);
extern void FUN_001619d0(void *a, unsigned short b);
extern void FUN_00160f80(int a, int b, unsigned short c, unsigned short d, int e);

/* FUN_001844e0 0x1844E0, 544 bytes */
short FUN_001844e0(char *p)
{
    short r = -1;
    short t0[64] = {
        0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e,
        0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36,
        0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36,
        0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36,
        0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e,
        0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36,
        0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36,
        0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36
    };
    unsigned short t1[16] = {
        0xf900, 0x6a00, 0xf280, 0x6a00, 0xf280, 0x6a00, 0xf280, 0x6a00,
        0xf900, 0x6a00, 0xf280, 0x6a00, 0xf280, 0x6a00, 0xf280, 0x6a00
    };
    unsigned short t2[8] = { 0, 1, 2, 2, 0, 1, 2, 2 };
    int s;
    unsigned int n;
    int i;

    s = FUN_00183930(p, actor_getSide(*(int *)(p + 0xdc)) & 0xff);
    n = FUN_00183ad0(p);
    if ((*(int *)(p + 0x494) & 0x1600) == 0x1600 && n < 4) {
        *(unsigned char *)(p + 0x4f1) = 0;
        *(unsigned char *)(p + 0x4f2) = 0;
        *(unsigned char *)(p + 0x4f3) = 0;
        *(unsigned char *)(p + 0x4f4) = 7;
        *(int *)(p + 0x494) &= ~0x1000;
        *(int *)(p + 0x494) &= ~0x6000;
        *(int *)(p + 0x494) |= 0x8000;
        if (n == 0) {
            *(int *)(p + 0x494) |= 0x2000;
            *(unsigned char *)(p + 0x4f1) = 2;
        }
        if (*(int *)(p + 0x48c) & 8) {
            i = (unsigned char)s;
            r = t0[i * 8 + 6];
        } else {
            i = (unsigned char)s;
            r = t0[i * 8 + 2];
        }
        *(unsigned char *)(p + 0x4f2) = 3;
        *(int *)(p + 0x494) |= 0x4000;
        if ((unsigned char)s == 0 || (unsigned char)s == 4) {
            *(unsigned char *)(p + 0x4f3) = 0xb;
        } else {
            *(unsigned char *)(p + 0x4f3) = 0x13;
        }
        FUN_001619d0(p + 0x5f8, t2[i]);
        FUN_00160f80(1, 6, t1[i * 2], t1[i * 2 + 1], (int)p);
        FUN_00160f80(2, 1, 0, 0, (int)p);
    }
    return r;
}
