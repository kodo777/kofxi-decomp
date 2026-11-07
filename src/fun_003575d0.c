#include "symbols.h"

extern unsigned char g_1dfbed2;
extern unsigned char g_1dfbf15;
extern unsigned char g_1dfbf16;
extern unsigned char g_1dfbf00;
extern int g_1dfbeec;
extern int g_1dfbef0;
extern unsigned short g_1dfbf02;
extern int FUN_003114d0(void);

/* FUN_003575d0 0x3575D0, 192 bytes */
int FUN_003575d0(void)
{
    switch (g_1dfbed2) {
    case 0:
        g_1dfbf15 = 7;
        g_1dfbf16 = 7;
        g_1dfbf00 = 1;
        g_1dfbeec = 3;
        g_1dfbef0 = 3;
        g_1dfbed2 = g_1dfbed2 + 1;
        break;
    }
    if (g_1d4d918 & 0x80) {
        if (g_9e9720 == FUN_003114d0()) {
            g_1dfbf02 = 0x200;
            return 1;
        }
        return 2;
    }
    if (g_1d4d918 & 0x40000) {
        return 2;
    }
    return 0;
}
