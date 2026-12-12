/* NON-MATCHING best attempt: best 96.0% (was 94.4%): opt_unpromotetypes pragma gives the right length (94.8%); c++/c-- instead of c = c +/- 1 makes the increments use raw s2 like the target (96.0%); inlining the g_3d4c58[a] temp made no change. Remaining: in the v<90 store the target loads g_3d4c58[a] before g_3d4060 and does andi c after both loads (ours does andi c+slti first); case 95 sll/lw registers swapped (a0/a1); the 0x4000 path addu a1 is c*2+base in the target, base+c*2 in ours (writing g + c*2 or (ushort*)g + c changed nothing); the jump table needs its own --rodata (@91 vs jtbl_00405210). Next: permuter on the v<90 block, or try writing the store address as a separate pointer temp after the g_3d4c58 load */
#include "symbols.h"

extern unsigned short g_1dfbe92, g_1dfbe94;
extern char s_3d4ad0[];
extern char *g_3d4060;
extern unsigned short g_3d4c58[];
extern int pad_readButtons(int, int, int);
extern int menu_moveCursorByTable(char *, int, int);
extern void FUN_0014e3f0(int, int);
extern void net_startScreenExit(SceneFn);
extern void FUN_00127120(void *, void *, int);
extern void *FUN_001272d8(void *, int, int);

/* FUN_00347aa0 0x347AA0, 816 bytes */
#pragma push
#pragma opt_unpromotetypes on
void FUN_00347aa0(void)
{
    unsigned short a = g_1dfbe90;
    unsigned short b = g_1dfbe92;
    unsigned short c = g_1dfbe94;
    unsigned short pad = pad_readButtons(3, 2, 0);
    unsigned short r;
    unsigned short s;
    unsigned int q;

    r = menu_moveCursorByTable(s_3d4ad0, b & 0xff, pad);
    s = r & 0xff;
    q = (unsigned short)pad;
    if (q & 0x2000) {
        unsigned short v = s;
        if (v != 96)
            FUN_0014e3f0(294, 0);
        else
            FUN_0014e3f0(318, 0);
        if (v < 90) {
            *(unsigned short *)(g_3d4060 + c * 2 + 0x220) = v + g_3d4c58[a];
            if (c < 7)
                c++;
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
                    c++;
                break;
            case 96:
                net_startScreenExit(g_1dfbea0);
                break;
            case 97:
                if (*(unsigned short *)(g_3d4060 + 0x220) == 0xffff)
                    net_startScreenExit(g_1dfbea0);
                else
                    net_startScreenExit((SceneFn)g_1dfbe9c);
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
            net_startScreenExit((SceneFn)g_1dfbe9c);
            return;
        } else {
            FUN_0014e3f0(318, 0);
        }
    } else if (q & 0x4000) {
        char *p;
        FUN_0014e3f0(318, 0);
        p = (char *)((unsigned short *)g_3d4060 + (c & 0xffff));
        if (*(unsigned short *)(p + 0x220) != 0xffff)
            FUN_00127120(p + 0x220, g_3d4060 + ((c & 0xffff) + 1) * 2 + 0x220, 16);
        else if (c)
            c--;
    }
    g_1dfbe90 = a;
    g_1dfbe92 = s;
    g_1dfbe94 = c;
}
#pragma pop
