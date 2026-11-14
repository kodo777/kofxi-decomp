#include "symbols.h"

extern unsigned short g_1dcf370;
extern int g_9bd430[32];
extern void FUN_00197ff0(void);
extern void FUN_001982c0(int a0, int *out, int *a2);
extern signed char FUN_00198080(unsigned char a, unsigned char b);

/* FUN_0032d0a0 0x32D0A0, 208 bytes */
int FUN_0032d0a0(void)
{
    switch (g_1dcf370) {
    case 0:
        FUN_00197ff0();
        FUN_001982c0((int)g_3d1820 + g_settings.opt0 * 20, g_9bd430, &g_1dcf368);
        g_1dcf370 = g_1dcf370 + 1;
    case 1:
        if (FUN_00198080(0, 1) != -2) {
            FUN_0032c890(5, g_1dcf368);
            return 1;
        }
    default:
        return 0;
    }
}
