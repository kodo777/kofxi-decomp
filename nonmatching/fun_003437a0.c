/* NON-MATCHING best attempt: best 71.7%: the unfolded 'move a3,zero' is reproduced by reading back buf[1] right after buf[1]=0 (store-to-load forwarding: t = ((buf[1]+eaa)<<8)+c, sizes then equal at 212 bytes, 70.1%); left: schedule (target loads eaa/ea9 + andi c before sw zero 0x24 / li 1, a4/a5 used in ours) and addu operand order (operand swap in C has no effect). Tried: inline pack4() helper (0 folded, 71.7%), 2-arg call with one big expression (63%), 4-arg call (a2=ea9,a3=t) with buf[1] (70.1%) */
#include "symbols.h"

extern unsigned char g_9e94f0;   /* 0x9E94F0 */
extern unsigned char g_1dfbea8;  /* 0x1DFBEA8 */
extern unsigned char g_1dfbea9;  /* 0x1DFBEA9 */
extern unsigned char g_1dfbeaa;  /* 0x1DFBEAA */
extern char s_9e9550[];          /* 0x9E9550 */

static inline int pack4(unsigned char a, unsigned char b, unsigned char c, unsigned char d)
{
    int r = 0;
    r = (r + a) << 8;
    r = (r + b) << 8;
    r = (r + c) << 8;
    r = r + d;
    return r;
}

/* FUN_003437a0 0x3437A0, 224 bytes */
void FUN_003437a0(void)
{
    int buf[0xDF];
    unsigned char c;
    int t;
    int b;

    if (g_1dedd90 == 0) {
        c = g_9e94f0;
    } else {
        c = g_9e94f8;
    }
    FUN_001272d8(buf, 0, 0x37C);
    buf[1] = 0;
    t = c + ((buf[1] + g_1dfbeaa) << 8);
    b = g_1dfbea9;
    buf[0] = 1;
    g_1de4308 = g_1dfbea8;
    buf[2] = 0;
    buf[0x37] = g_1dfbea8 + (((t << 8) + b) << 8);
    FUN_00129f70(&buf[0x14], s_9e9550, b, t);
    FUN_0020fe58(g_1ddeab8, 0x1110, buf, 0x37C);
}
