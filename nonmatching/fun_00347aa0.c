/* NON-MATCHING best attempt: best 91.8%: remaining diff is the v<90 branch scheduling/CSE of c&0xffff and v-90 hoist (a1 vs v1); pad copy fixed via unsigned int q = (unsigned short)pad; tried s types, 96 compare order */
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
            *(unsigned short *)(g_3d4060 + (c & 0xffff) * 2 + 0x220) = v + g_3d4c58[a];
            if ((c & 0xffff) < 7)
                c = c + 1;
        } else {
            switch (v - 90) {
            case 0:
            case 1:
            case 2:
                a = v - 90;
                break;
            case 3:
                FUN_001272d8(g_3d4060 + 0x220, 255, 32);
                c = 0;
                break;
            case 4:
                if (c)
                    c = c - 1;
                break;
            case 5:
                if ((c & 0xffff) < 7 && *(unsigned short *)(g_3d4060 + (c & 0xffff) * 2 + 0x220) != 0xffff)
                    c = c + 1;
                break;
            case 6:
                FUN_00343580(g_1dfbea0);
                break;
            case 7:
                if (*(unsigned short *)(g_3d4060 + 0x220) == 0xffff)
                    FUN_00343580(g_1dfbea0);
                else
                    FUN_00343580((SceneFn)g_1dfbe9c);
                break;
            }
        }
    } else if (q & 0x400) {
        FUN_0014e3f0(294, 0);
        a = a ? a - 1 : 2;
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
        p = g_3d4060 + (c & 0xffff) * 2;
        if (*(unsigned short *)(p + 0x220) != 0xffff)
            FUN_00127120(p + 0x220, g_3d4060 + ((c & 0xffff) + 1) * 2 + 0x220, 16);
        else if (c)
            c = c - 1;
    }
    g_1dfbe90 = a;
    g_1dfbe92 = s;
    g_1dfbe94 = c;
}
