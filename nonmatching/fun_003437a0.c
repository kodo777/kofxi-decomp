/* NON-MATCHING best attempt: best 71.5%: target keeps constant 0 in a3 (not folded) and a1=andi c early; load/schedule order differs; 4-arg call (a2=ea9,a3=packed) tried, locals tried */
#include "symbols.h"

extern unsigned char g_9e94f0;   /* 0x9E94F0 */
extern unsigned char g_1dfbea8;  /* 0x1DFBEA8 */
extern unsigned char g_1dfbea9;  /* 0x1DFBEA9 */
extern unsigned char g_1dfbeaa;  /* 0x1DFBEAA */
extern char s_9e9550[];          /* 0x9E9550 */

/* FUN_003437a0 0x3437A0, 224 bytes */
void FUN_003437a0(void)
{
    int buf[0xDF];
    unsigned char c;
    int t;
    int b;
    int d;

    if (g_1dedd90 == 0) {
        c = g_9e94f0;
    } else {
        c = g_9e94f8;
    }
    FUN_001272d8(buf, 0, 0x37C);
    t = 0;
    t = ((t + g_1dfbeaa) << 8) + c;
    b = g_1dfbea9;
    d = g_1dfbea8;
    buf[1] = 0;
    buf[0] = 1;
    g_1de4308 = d;
    buf[2] = 0;
    buf[0x37] = (((t << 8) + b) << 8) + d;
    FUN_00129f70(&buf[0x14], s_9e9550, b, t);
    FUN_0020fe58(g_1ddeab8, 0x1110, buf, 0x37C);
}
