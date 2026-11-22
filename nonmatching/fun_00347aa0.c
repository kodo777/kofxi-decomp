/* NON-MATCHING best attempt: best 94.4% (was 91.8%): switch(v) with case 90..97 (not switch(v-90)) fixed the v-90 recompute/hoist; a = (a == 0) ? 2 : a - 1 fixed the 0x400 bnezl polarity. Remaining: c (unsigned short, s2) gets CSE'd as andi copy (a2) in the v<90 store/compare and cases 94/95 (target uses s2 raw for c+1/c-1, re-andi per use; ours +4 bytes), target loads g_3d4c58[a] before g_3d4060 in v<90 store; 0x4000 addu operand order (c*2 + base). Tried: plain c vs (c&0xffff) (no change), temp for g_3d4c58[a] (no change), p = c*2 + g (no change) */
#include "symbols.h"

extern unsigned short g_1dfbe92, g_1dfbe94;
extern char s_3d4ad0[];
extern char *g_3d4060;
extern unsigned short g_3d4c58[];
extern int FUN_001a3420(int, int, int);
extern int FUN_00342a40(char *, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_00343580(SceneFn);
extern void FUN_00127120(void *, void *, int);
extern void *FUN_001272d8(void *, int, int);

/* FUN_00347aa0 0x347AA0, 816 bytes */
void FUN_00347aa0(void)
{
    unsigned short a = g_1dfbe90;
    unsigned short b = g_1dfbe92;
    unsigned short c = g_1dfbe94;
    unsigned short pad = FUN_001a3420(3, 2, 0);
    unsigned short r;
    unsigned short s;
    unsigned int q;

    r = FUN_00342a40(s_3d4ad0, b & 0xff, pad);
    s = r & 0xff;
    q = (unsigned short)pad;
    if (q & 0x2000) {
        unsigned short v = s;
        if (v != 96)
            FUN_0014e3f0(294, 0);
        else
            FUN_0014e3f0(318, 0);
        if (v < 90) {
            unsigned short t = g_3d4c58[a];
            *(unsigned short *)(g_3d4060 + c * 2 + 0x220) = v + t;
            if (c < 7)
                c = c + 1;
        } else {
            switch (v) {
            case 90:
            case 91:
            case 92:
                a = v - 90;
                break;
            case 93:
                FUN_001272d8(g_3d4060 + 0x220, 255, 32);
                c = 0;
                break;
            case 94:
                if (c)
                    c = c - 1;
                break;
            case 95:
                if (c < 7 && *(unsigned short *)(g_3d4060 + c * 2 + 0x220) != 0xffff)
                    c = c + 1;
                break;
            case 96:
                FUN_00343580(g_1dfbea0);
                break;
            case 97:
                if (*(unsigned short *)(g_3d4060 + 0x220) == 0xffff)
                    FUN_00343580(g_1dfbea0);
                else
                    FUN_00343580((SceneFn)g_1dfbe9c);
                break;
            }
        }
    } else if (q & 0x400) {
        FUN_0014e3f0(294, 0);
        a = (a == 0) ? 2 : a - 1;
    } else if (q & 0x800) {
        FUN_0014e3f0(294, 0);
        a = (a == 2) ? 0 : a + 1;
    } else if (q & 8) {
        if (*(unsigned short *)(g_3d4060 + 0x220) != 0xffff) {
            FUN_0014e3f0(294, 0);
            FUN_00343580((SceneFn)g_1dfbe9c);
            return;
        } else {
            FUN_0014e3f0(318, 0);
        }
    } else if (q & 0x4000) {
        char *p;
        FUN_0014e3f0(318, 0);
        p = (c & 0xffff) * 2 + g_3d4060;
        if (*(unsigned short *)(p + 0x220) != 0xffff)
            FUN_00127120(p + 0x220, g_3d4060 + ((c & 0xffff) + 1) * 2 + 0x220, 16);
        else if (c)
            c = c - 1;
    }
    g_1dfbe90 = a;
    g_1dfbe92 = s;
    g_1dfbe94 = c;
}
