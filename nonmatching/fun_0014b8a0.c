/* NON-MATCHING best attempt: best 96.5%: 's == *(p=&g_415d40+(c=(uchar)b))' (s first) fixes the case-1 branch structure (90.1 -> 96.5%, same instr stream minus 1 saved reg); left: target keeps b (s4) separate from p (s0) -> 6 saved regs (s0-s5, frame 0x70) vs ours 5 (b coalesced with p), and bne v1,s2 operand order. Tried: opt_repositioncode pragma (79.9%, worse), decl order p,c,q,s (96.4%). Next: permuter (register-only), b kept live in case 1 */
#include "symbols.h"

extern void FUN_001284a8(char *fmt, ...);
extern void snd_startAfsRead();
extern int snd_pollAfsRead();
extern char s_3dce00[], s_3dce20[], s_3dce38[];
extern int g_415d08;
extern unsigned char g_415d20;
extern unsigned short g_35e180[];
extern int g_392090[];
extern char g_47b2c0[];

/* FUN_0014b8a0 0x14B8A0, 464 bytes */
void FUN_0014b8a0(unsigned short a, int b)
{
    a = (unsigned short)a & 0x3F;
    if (a >= 48) {
        FUN_001284a8(s_3dce00, a);
        a = 48;
    }
    switch (g_415d20) {
    case 0:
        return;
    case 1: {
        unsigned short s;
        unsigned short *q;
        int c;
        unsigned char *p;
        s = a;
        q = &g_35e180[s];
        if (*q == 0xFFFF || s == *(p = &g_415d40 + (c = (unsigned char)b))) {
            g_415d20 = 0;
            return;
        }
        FUN_001b04a0(g_415d08);
        g_415d08 = 0;
        snd_startAfsRead(*q, g_47b2c0 + c * 0x46000);
        FUN_001284a8(s_3dce20, c, s, g_392090[s]);
        *p = a;
        g_415d20++;
        break;
    }
    case 2:
        if (snd_pollAfsRead(g_35e180[(unsigned short)a], g_47b2c0 + (unsigned char)b * 0x46000) != 0) {
            FUN_001284a8(s_3dce38);
            g_415d20 = 0;
        }
        break;
    }
}
