/* NON-MATCHING best attempt: best 97.0%: case 1 passes (unsigned char)b directly to snd_startAfsRead/FUN_001284a8 (c only in the p= compare; 96.5 -> 97.0%): s/q/c/p regs now match target (s2,s3,s1,s0); left only b in s0 coalesced with p (target b s4, a s5, 6 saved regs, frame 0x70) + bne s2,v1 vs v1,s2. b as unsigned char param: same 97.0%. Worse: array-index compare/store (&g_415d40)[c] (88.1%), p=&g_415d40+(uchar)b without c (93.4%), store via (&g_415d40)[(uchar)b] (92.9%). Next: permuter (register-only) */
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
void FUN_0014b8a0(unsigned short a, unsigned char b)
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
        snd_startAfsRead(*q, g_47b2c0 + (unsigned char)b * 0x46000);
        FUN_001284a8(s_3dce20, (unsigned char)b, s, g_392090[s]);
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
