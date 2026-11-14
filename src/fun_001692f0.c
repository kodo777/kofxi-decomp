#include "symbols.h"
#include "challenge.h"

extern int FUN_00171ab0(int a);
extern unsigned short FUN_00168420(int a);
extern unsigned char FUN_00168d30(int a);
extern int FUN_001684e0(char *a, int b, int c, int d);

extern int g_362cd0[];
extern int g_362d10[];
extern char s_362040[];
extern char s_361f50[];

/* FUN_001692f0 0x1692F0, 336 bytes */
unsigned short FUN_001692f0(char *a)
{
    unsigned int f;
    unsigned int g;
    unsigned int i;
    f = FUN_00168420(FUN_00171ab0(*(int *)(a + 0xDC))) & 0xFFFF;
    if (g_gameMode == 7 && ((*(unsigned int *)(a + 0xDC) & 0xC) >> 2) == g_9e9720) {
        if ((*(volatile unsigned char *)&g_challenge.b0b) != 0) {
            f = 0;
        }
        if (((*(volatile unsigned int *)&g_challenge.flags) & 0x40000000) && ((unsigned short)f & 1)) {
            f = (unsigned short)(f & 0xFFFE);
        }
    }
    i = FUN_00168d30(f) & 0xFF;
    g = f & 0xFFFF;
    if (g & 1) {
        return FUN_001684e0(a, g_362cd0[i & 0xFF], g_362d10[i & 0xFF], 0);
    } else if (g & 2) {
        return FUN_001684e0(a, (int)s_362040, 5, 0);
    } else {
        return FUN_001684e0(a, (int)s_361f50, 10, 0);
    }
}
