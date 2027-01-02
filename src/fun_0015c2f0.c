#include "symbols.h"

extern unsigned char g_9b4074;
extern unsigned char g_9b4070[];
extern unsigned char g_9b4078[];
extern unsigned char g_9b4080;
extern unsigned char g_9b4071;
extern unsigned char g_9b4072;
extern unsigned char g_9b4073;
extern int g_9b407c[];
extern int g_9b40f8;
extern int g_9b40fc;
extern int g_9b4100;
extern int g_9b4104;
extern int g_9bd9c0;

/* fx_resetScreenDimState_2 0x15C2F0, 352 bytes */
/* desc: identical body to fx_resetScreenDimState; zeroes the follow list, screen dim counters and side work records during loading
 * and reloads. */
void fx_resetScreenDimState_2(void)
{
    int i;

    g_9bd9c8 = 0;
    g_9bd9c0 = 0;
    g_9b4060 = 0;
    for (i = 0; i < 32; i++)
        g_9b3fe0[i] = 0;
    g_9b4074 = 0;
    g_9b4070[0] = 0;
    g_9b4078[0] = 0;
    g_9b407c[0] = 0;
    g_9b4080 = 0;
    g_sideWork[0].i00 = 0;
    g_sideWork[0].i04 = 0;
    g_sideWork[0].i08 = 0;
    g_sideWork[0].i0c = 0;
    g_9b4071 = 0;
    g_sideWork[0].b10 = 0;
    g_sideWork[0].i14 = 0;
    g_sideWork[0].b18 = 0;
    g_sideWork[1].i00 = 0;
    g_sideWork[1].i04 = 0;
    g_sideWork[1].i08 = 0;
    g_sideWork[1].i0c = 0;
    g_9b4072 = 0;
    g_sideWork[1].b10 = 0;
    g_sideWork[1].i14 = 0;
    g_sideWork[1].b18 = 0;
    g_sideWork[2].i00 = 0;
    g_sideWork[2].i04 = 0;
    g_sideWork[2].i08 = 0;
    g_sideWork[2].i0c = 0;
    g_9b4073 = 0;
    g_sideWork[2].b10 = 0;
    g_sideWork[2].i14 = 0;
    g_sideWork[2].b18 = 0;
    g_9b40f8 = 0;
    g_9b40fc = 0;
    g_9b4100 = 0;
    g_9b4104 = 0;
}
