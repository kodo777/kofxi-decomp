#include "symbols.h"
extern void FUN_002eccb0(void);
extern unsigned short pad_getSlotInput(int a, int b);
extern void FUN_0010f948(char *s);
extern void FUN_002099d0(void (*fn)(void));
extern char s_4054c8[];
extern char s_4054d8[];
extern char s_4054e8[];
extern int g_1dfbdc0;
extern int g_1ddfe50;
extern int g_9e95a0;
extern int g_9e95a4;
extern int g_9e95a8;
extern int g_9e95ac;
extern unsigned char g_9e94a0;
extern unsigned char g_9e94f8;
extern unsigned char g_9e9500;

/* net_resultPrepare 0x351C90, 592 bytes */
/* desc: Scene state after a net battle that works out win, loss or other result, updates the streak and result values, and starts
 * the result send. */
void net_resultPrepare(void)
{
    int mask = sides_getB06Mask();
    int mode;

    g_1dfbdc0 = 0;
    if (mask == 1) {
        g_1dfbdc0 = pad_getSlotInput(0, 1);
    } else if (mask == 2) {
        g_1dfbdc0 = pad_getSlotInput(1, 1);
    }
    if (mask != 0) {
        if (mask & (1 << g_9e9490)) {
            g_1ddfe50 = mode = 3;
        } else {
            g_1ddfe50 = mode = 1;
        }
    } else {
        g_1ddfe50 = mode = 2;
    }
    g_9e95a0 = (unsigned int)g_sides[g_9e9490].i44 / 20000;
    if ((long)mode >= 3) {
        FUN_0010f948(s_4054c8);
        g_9e95a4 = 100 - g_9e94f8;
        if (g_9e94f8 < g_9e9500) {
            g_9e95a8 = g_9e9500 - g_9e94f8;
        }
        if (g_9e94a0 < 10) {
            g_9e94a0 = g_9e94a0 + 1;
            g_9e95ac = g_9e94a0 * 3;
        } else {
            if (g_9e94a0 < 99) {
                g_9e94a0 = g_9e94a0 + 1;
            }
            g_9e95ac = 30;
        }
        g_9e9498 = g_9e94a0;
    } else if ((long)mode == 1) {
        FUN_0010f948(s_4054d8);
        g_9e95a4 = -g_9e94f8;
        if (g_9e9500 < g_9e94f8) {
            g_9e95a8 = -(g_9e94f8 - g_9e9500);
        }
        g_9e94a0 = 0;
    } else {
        FUN_0010f948(s_4054e8);
        g_9e9498 = 0;
    }
    g_9e9478 = 0x1000000;
    FUN_002eccb0();
    FUN_002099d0(net_resultSendInit);
}
