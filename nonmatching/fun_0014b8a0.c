/* NON-MATCHING best attempt: best 90.1%: target uses 6 saved regs (s0-s5; b kept live in s4 separate from andi'd copy s1), ours coalesces b with p into 5 regs; tried int/uchar b, c temp, param reassign */
#include "symbols.h"

extern void FUN_001284a8();
extern void FUN_0014acb0();
extern int FUN_0014ad20();
extern char s_3dce00[], s_3dce20[], s_3dce38[];
extern int g_415d08;
extern unsigned char g_415d20;
extern unsigned short g_35e180[];
extern int g_392090[];
extern char g_47b2c0[];

/* FUN_0014b8a0 0x14B8A0, 464 bytes */
void FUN_0014b8a0(int a, unsigned char b)
{
    unsigned short idx;
    int c;
    unsigned char *p;

    a = (unsigned short)a & 0x3F;
    if (a >= 48) {
        FUN_001284a8(s_3dce00, a);
        a = 48;
    }
    switch (g_415d20) {
    case 0:
        return;
    case 1:
        idx = a;
        c = b;
        if (g_35e180[idx] == 0xFFFF || *(p = &g_415d40 + c) == idx) {
            g_415d20 = 0;
            return;
        }
        FUN_001b04a0(g_415d08);
        g_415d08 = 0;
        FUN_0014acb0(g_35e180[idx], g_47b2c0 + c * 0x46000);
        FUN_001284a8(s_3dce20, b, idx, g_392090[idx]);
        *p = a;
        g_415d20++;
        break;
    case 2:
        if (FUN_0014ad20(g_35e180[(unsigned short)a], g_47b2c0 + b * 0x46000) != 0) {
            FUN_001284a8(s_3dce38);
            g_415d20 = 0;
        }
        break;
    }
}
