#include "symbols.h"
#include "challenge.h"

extern int FUN_00171ab0(int a);
extern unsigned short FUN_00168420(int a);
extern unsigned char FUN_00168d30(unsigned short a);
extern int FUN_001684e0(void *o, int a, int b, int c);
extern int g_362cd0[];
extern int g_362d10[];
extern char s_362040[];
extern char s_361f50[];

/* FUN_001696e0 0x1696E0, 368 bytes */
unsigned short FUN_001696e0(char *o)
{
    unsigned char idx;
    unsigned short s0;

    if (*(unsigned int *)(o + 0x48c) & 0x80000) {
        return 0xffff;
    }
    s0 = FUN_00168420(FUN_00171ab0(*(int *)(o + 0xdc)));

    if (g_gameMode == 7) {
        if (((*(unsigned int *)(o + 0xdc) & 0xc) >> 2) == g_9e9720) {
            if ((*(volatile unsigned char *)&g_challenge.b0b) != 0) {
                s0 = 0;
            }
            if ((*(volatile unsigned int *)&g_challenge.flags) & 0x40000000) {
                if (s0 & 1) {
                    s0 &= 0xfffe;
                }
            }
        }
    }
    idx = FUN_00168d30(s0);
    if ((s0 & 9) == 9) {
        return FUN_001684e0(o, g_362cd0[idx], g_362d10[idx], 0);
    } else if (s0 & 2) {
        return FUN_001684e0(o, (int)s_362040, 5, 0);
    } else {
        return FUN_001684e0(o, (int)s_361f50, 10, 0);
    }
}
