/* NON-MATCHING best attempt: best 59.2%: target keeps arg in s1 (move s1,a0; andi s0,s1) with a larger frame (0x30) and t-reg temps; ours has no s1 copy and different scheduling. Tried int/unsigned char param, unsigned char local, separate D_9BDB94/98/9C/64 externs with s*0x248 byte offsets, g_sides fields. Needs an extra live copy of arg (maybe an inlined helper). */
#define FUN_00155780 FUN_00155780_symbols_h
#include "symbols.h"
#undef FUN_00155780

extern unsigned char g_9bd9d8;
extern unsigned char g_9bdb5a_[];
extern int D_9BDB94[], D_9BDB98[], D_9BDB9C[];
extern short D_9BDB64[];
extern void FUN_0019f740(int a);
extern void FUN_001307e0(int a, int b);
extern void FUN_0014e0e0(void);

/* FUN_00155780 0x155780, 320 bytes */
void FUN_00155780(unsigned char arg0)
{
    int s = arg0;
    int bit;
    int off;
    FUN_0019f740(s);
    bit = (1 << s) & 0xFF;
    g_9bdb10 |= bit;
    g_9bdb08 |= bit;
    g_9bdab8[s] = 1;
    g_9bdaf0 &= ~((1 << s) | ((1 << s) << 2));
    off = s * 0x248;
    *(unsigned char *)((char *)&g_9bdb5a + off) = 1;
    *(int *)((char *)D_9BDB94 + off) = 0;
    *(int *)((char *)D_9BDB98 + off) = 0;
    *(int *)((char *)D_9BDB9C + off) = 0;
    *(short *)((char *)D_9BDB64 + off) = 0;
    g_9bb828[s] = 0xFF;
    g_9bb820[s] = 0xFF;
    FUN_001307e0(0, 0);
    g_9bd9d8 = 0;
    FUN_0014e0e0();
}
