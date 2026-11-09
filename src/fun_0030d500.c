#include "symbols.h"

extern unsigned short g_1d21e40;
extern unsigned char g_1d21e38;
extern int g_1d21e08, g_1d21e28, g_1d31e60, g_1d31e68;
extern char g_1d347a0[];
#define g_9bd9c0_f (*(float *)&g_9bd9c0)
void FUN_0030d4a0(void *a);
void FUN_0030b230(void *a);
void FUN_0030bf00(void *a);
void FUN_0030b260(void);
void FUN_003098c0(void);
void FUN_0030aa00(void *a);
void FUN_0031f0a0(float f);

/* FUN_0030d500 0x30D500, 304 bytes */
void FUN_0030d500(void)
{
    if (g_1d21e40 == 0) {
        if (g_9e9738 != 0) {
            if (g_1d21e38 == 0) {
                return;
            }
        } else {
            if (g_1d11df0 == 0) {
                g_1d21e38 = 0;
                return;
            }
        }
        g_1d21e30 = 0;
        g_1d21e18 = 0;
        g_1d21e10 = 0;
        g_1d21e08 = 0;
        g_1d31e60 = 0;
        g_1d21e28 = 0;
        g_1d31e68 = -1;
        if (g_9e9738 == 0) {
            FUN_0030d4a0(g_1d347a0);
        }
        FUN_0030b230(g_1d347a0);
        FUN_0030bf00(g_1d347a0);
        FUN_0030b260();
        FUN_003098c0();
        FUN_0030aa00(g_1d347a0);
        if (g_9bd9c8 & 2) {
            FUN_0031f0a0(g_9bd9c0_f);
        }
        g_1d21e38 |= 0xF0;
        g_1d11df0 = 0;
    }
}
