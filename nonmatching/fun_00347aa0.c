/* NON-MATCHING best attempt: best 99.9% (objdiff shows 100.0%, image differs by one word; start with --rodata 0x405210 0x405230 for the jump table). NameBuf struct view plus pointer temps fixed the v<90 store (t = g_3d4c58[a] first, then nb = (NameBuf *)g_3d4060; nb->name[c] = v + t: 96 -> 99.9%) and the case 95 a0/a1 swap (nb temp inside if (c < 7)). Remaining: 0x4000 path at 0x347d54, target addu a1,a0,a3 (c*2 first), ours addu a1,a3,a0; operand order in the source changes nothing; p = ((NameBuf *)g)->name + c with a g temp was worse (98.4%, +4 bytes); &p->name[c] / &p->name[c+1] was worse (95.2%). Next: permuter on the 0x4000 block. */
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

typedef struct {
    char pad[0x220];
    unsigned short name[8];
} NameBuf;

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
            unsigned short t = g_3d4c58[a];
            NameBuf *nb = (NameBuf *)g_3d4060;
            nb->name[c] = v + t;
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
                if (c < 7) {
                    NameBuf *nb = (NameBuf *)g_3d4060;
                    if (nb->name[c] != 0xffff)
                        c++;
                }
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
