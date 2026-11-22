/* NON-MATCHING best attempt: best 90.1%: retry 20261122: unsigned short a param (FUN_0014b2f0 shape) fixed daddiu 0x30; case1 as '*q==0xFFFF || *(p=&g_415d40+(c=(uchar)b))==s' with int c, ushort s, ushort *q now gives identical instruction stream except bne operand order (target bne v1,s2 = *p first) and regs: b still coalesced with p (5 saved regs vs 6). Dropping p for (&g_415d40)[c] lost the CSE (worse). Untried: s==*p order, b as unsigned short/char param with this shape, decl order permutations, permuter */
#include "symbols.h"

extern void FUN_001284a8(char *fmt, ...);
extern void FUN_0014acb0();
extern int FUN_0014ad20();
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
        if (*q == 0xFFFF || *(p = &g_415d40 + (c = (unsigned char)b)) == s) {
            g_415d20 = 0;
            return;
        }
        FUN_001b04a0(g_415d08);
        g_415d08 = 0;
        FUN_0014acb0(*q, g_47b2c0 + c * 0x46000);
        FUN_001284a8(s_3dce20, c, s, g_392090[s]);
        *p = a;
        g_415d20++;
        break;
    }
    case 2:
        if (FUN_0014ad20(g_35e180[(unsigned short)a], g_47b2c0 + (unsigned char)b * 0x46000) != 0) {
            FUN_001284a8(s_3dce38);
            g_415d20 = 0;
        }
        break;
    }
}
