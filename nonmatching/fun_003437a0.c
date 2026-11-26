/* NON-MATCHING best attempt: best 75.0%: locals a=eaa,b=ea9 loaded right after the memset + buf[1]=0 read back (t = ver(buf[1]+a, c)) + inline ver(int hi, unsigned char lo){return (hi<<8)+lo;} nested for buf[0x37]=ver(ver(t,b),d), d=ea8 local stored to g_1de4308: 212 bytes, ea9 now loaded early into a2; left: register choice only (target eaa->a0, zero->a3, c->a1, ea8->v1; ours a2/a1/a0/a4) plus sw 0x20/0x28 placement. Tried this run: ver() with literal 0 (0 folded, 71.6%), precomputing u=ver(t,b) before buf[0]=1 (70.2%). Next: permuter on the 75% version (register-only diff) */
#include "symbols.h"

extern unsigned char g_9e94f0;   /* 0x9E94F0 */
extern unsigned char g_1dfbea8;  /* 0x1DFBEA8 */
extern unsigned char g_1dfbea9;  /* 0x1DFBEA9 */
extern unsigned char g_1dfbeaa;  /* 0x1DFBEAA */
extern char s_9e9550[];          /* 0x9E9550 */

static inline int ver(int hi, unsigned char lo)
{
    return (hi << 8) + lo;
}

/* FUN_003437a0 0x3437A0, 224 bytes */
void FUN_003437a0(void)
{
    int buf[0xDF];
    unsigned char c;
    int t;
    unsigned char a, b, d;

    if (g_1dedd90 == 0) {
        c = g_9e94f0;
    } else {
        c = g_9e94f8;
    }
    FUN_001272d8(buf, 0, 0x37C);
    a = g_1dfbeaa;
    b = g_1dfbea9;
    buf[1] = 0;
    t = ver(buf[1] + a, c);
    buf[0] = 1;
    d = g_1dfbea8;
    g_1de4308 = d;
    buf[2] = 0;
    buf[0x37] = ver(ver(t, b), d);
    FUN_00129f70(&buf[0x14], s_9e9550, b, t);
    FUN_0020fe58(g_1ddeab8, 0x1110, buf, 0x37C);
}
