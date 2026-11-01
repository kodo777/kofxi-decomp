/* NON-MATCHING best attempt: best 96.2%: only case 12 differs: original keeps &D_0105E880 in s1 (frame 0x50) and computes p+0x20400 as lui/ori/addu, CW folds the constant address everywhere. Also tried (retry 2): struct-pointer form p=&struct, p->a/p->b (96.2%), static inline helper taking char *p as parameter (96.2%); both still constant-propagated. Untried: volatile/opaque source for p, -O pragma around function */
#include "symbols.h"

extern void FUN_001a3f30(char *name, char *dst, int size);
extern void FUN_003019d0(int a, char *b);
extern int FUN_00342940();
extern void FUN_00154310(char *s);
extern void FUN_00127120(char *a, char *b, int c);

extern char D_00D6D880[], D_00E2D880[], D_01CCF500[], D_01CEF900[];
extern char D_01011480[], D_00F90480[], D_0105E880[];

static inline void load12a(char *buf, char *p)
{
    FUN_001a3f30(buf, p, 0xa5000);
    FUN_003019d0(2, p);
    FUN_003019d0(3, p + 0x20400);
}

static inline void load12b(char *buf, char *p)
{
    FUN_001a3f30(buf, p, 0x42000);
    FUN_00127120(D_00F90480, p, 0x40800);
}
extern unsigned char D_01CB0C7C;

/* FUN_00301ae0 0x301AE0, 1264 bytes */
void FUN_00301ae0(unsigned char a, unsigned char mode)
{
    char buf[32];

    switch (mode) {
    case 0:
        if ((g_9bec80 & 0x3fff) == 0x3fff) {
            if (FUN_00342940()) {
                a = 1;
            }
        }
        if (g_unk_1cb0c70[0] != a) {
            FUN_001297c8(buf, s_4031d0, a);
            FUN_001a3f30(buf, D_00D6D880, 0x60000);
            g_1cb0c90 = (int)D_00D6D880;
            g_unk_1cb0c70[0] = a;
        }
        break;
    case 1:
        if (g_unk_1cb0c70[1] != a) {
            FUN_001297c8(buf, s_4031e0, a);
            FUN_001a3f30(buf, D_00E2D880, 0x231000);
            g_unk_1cb0c70[1] = a;
        }
        g_1cb0c80 = (int)D_00E2D880 + g_3d1870[g_1dde820] * 0x20400;
        break;
    case 3:
        if (g_unk_1cb0c70[3] != 3) {
            FUN_001297c8(buf, s_4031e0, 1);
            FUN_001a3f30(buf, D_01CCF500, 0x42000);
            g_1cb0c80 = (int)D_01CCF500;
            g_unk_1cb0c70[3] = 3;
        }
        break;
    case 4:
        if (g_unk_1cb0c70[3] != 4) {
            FUN_001297c8(buf, s_4031e0, 2);
            FUN_001a3f30(buf, D_01CCF500, 0x42000);
            g_1cb0c80 = (int)D_01CCF500;
            g_unk_1cb0c70[3] = 4;
        }
        break;
    case 7:
        if (g_unk_1cb0c70[3] != 7) {
            FUN_001297c8(buf, s_4031e0, 3);
            FUN_001a3f30(buf, D_01CCF500, 0x42000);
            g_1cb0c80 = (int)D_01CCF500;
            g_unk_1cb0c70[3] = 7;
        }
        break;
    case 9:
        if (g_unk_1cb0c70[9] != 9) {
            FUN_001297c8(buf, s_4031e0, 3);
            FUN_001a3f30(buf, D_01CCF500, 0x42000);
            g_1cb0c80 = (int)D_01CCF500;
            g_unk_1cb0c70[9] = 9;
        }
        break;
    case 5:
        if (g_unk_1cb0c70[9] != 5) {
            FUN_001297c8(buf, s_4031e0, 2);
            FUN_001a3f30(buf, D_01CCF500, 0x42000);
            g_1cb0c80 = (int)D_01CCF500;
            g_unk_1cb0c70[9] = 5;
        }
        break;
    case 6:
        FUN_00154310(s_4031f8);
        break;
    case 10:
        if (g_unk_1cb0c70[10] != a) {
            if (a < 20) {
                FUN_001297c8(buf, s_403210, a + 1);
            } else {
                FUN_001297c8(buf, s_403230, a + 1);
            }
            FUN_001a3f30(buf, D_01011480, 0x21000);
            g_unk_1cb0c70[10] = a;
        }
        break;
    case 11:
        FUN_001a3f30(s_403250, D_01CCF500, 0x21000);
        if (a < 20) {
            FUN_001297c8(buf, s_403210, a + 1);
        } else {
            FUN_001297c8(buf, s_403230, a + 1);
        }
        FUN_001a3f30(buf, D_01CEF900, 0x21000);
        break;
    case 12:
        if (a == 2) {
            FUN_001297c8(buf, s_4031e0, a + 4);
            load12a(buf, D_0105E880);
            D_01CB0C7C = a;
        } else {
            FUN_001297c8(buf, s_4031e0, a + 4);
            load12b(buf, D_0105E880);
            D_01CB0C7C = a;
        }
        break;
    default:
        break;
    }
}
