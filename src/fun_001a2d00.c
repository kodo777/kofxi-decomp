#include "symbols.h"
extern void pad_pollAll(void);

extern unsigned char g_9bea10, g_9bea14;
extern unsigned char g_9e95b8;
extern int g_frameB;

/* sys_pollProgressiveCombo 0x1A2D00, 288 bytes */
/* desc: Polls the pads at boot for the button combination that requests the progressive mode flow and returns 0 when done waiting. */
int sys_pollProgressiveCombo(void)
{
    int t;
    pad_pollAll();
    if (g_9bea10 == 3) {
        pad_pollAll();
        if (((short)(g_9bea20 & 0x5000) ^ 0x5000) == 0) {
            g_9e95b8 = 1;
            return 0;
        }
    }
    if (g_9bea14 == 3) {
        pad_pollAll();
        if (((short)(g_9bea2c & 0x5000) ^ 0x5000) == 0) {
            g_9e95b8 = 1;
            return 0;
        }
    }
    if (g_9bea10 == 3 && g_9bea14 == 3) {
        g_9e95b8 = 0;
        return 0;
    }
    t = g_frameB + 1;
    g_frameB = t;
    if (t > 120) {
        g_9e95b8 = 0;
        return 0;
    }
    return 1;
}
