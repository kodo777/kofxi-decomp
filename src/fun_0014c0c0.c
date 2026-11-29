#include "symbols.h"
void FUN_001ba088(int a, int b);

extern int g_8fe4c0;
extern unsigned char g_35e058;
extern unsigned char g_9cb269;
extern unsigned char g_9cb26a;
extern int g_35e0b0[];
extern int g_415d90;

/* FUN_0014c0c0 0x14C0C0, 112 bytes */
void FUN_0014c0c0(unsigned char a)
{
    g_35e058 = a;
    if (g_9cb269 != 0 && a > 0x24) {
        g_415d90 = g_35e0b0[g_9cb26a & 7];
    }
    FUN_001ba088(g_8fe4c0, g_415d90);
}
