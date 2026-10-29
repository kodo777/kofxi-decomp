/* NON-MATCHING best attempt: C written (switch, 13-entry jtbl 0x403260, rodata 0x403260-0x4032a0) but unmatched/unverified: gen_splat_yaml.py drops the c unit fun_00301fd0 when a unit ends exactly where another starts (asm cut at e overwrites cut[s]); needs cfiles.tsv row order or generator fix (outside allowed edit list). Also D_00403298 symbol needed if rodata range covers 0x403298. */
#include "symbols.h"

extern int FUN_001297c8(char *buf, char *fmt, ...);
extern void FUN_001a3f30(char *name, int dst, int size);
extern void FUN_003019d0(int a, int b);
extern int FUN_00342940();
extern void FUN_00154310(char *s);
extern void FUN_00127120(int a, int b, int c);

/* FUN_00301ae0 0x301AE0, 1264 bytes */
void FUN_00301ae0(unsigned char a, unsigned char mode)
{
    char buf[32];

    switch (mode) {
    case 0:
        if ((g_9cec80 & 0x3fff) == 0x3fff) {
            if (FUN_00342940()) {
                a = 1;
            }
        }
        if (g_unk_1cb0c70[0] != a) {
            FUN_001297c8(buf, s_4031d0, a);
            FUN_001a3f30(buf, 0xd6d880, 0x60000);
            g_1cb0c90 = 0xd6d880;
            g_unk_1cb0c70[0] = a;
        }
        break;
    case 1:
        if (g_unk_1cb0c70[1] != a) {
            FUN_001297c8(buf, s_4031e0, a);
            FUN_001a3f30(buf, 0xe2d880, 0x231000);
            g_unk_1cb0c70[1] = a;
        }
        g_1cb0c80 = 0xe2d880 + g_3d1870[g_1dde820] * 0x20400;
        break;
    case 3:
        if (g_unk_1cb0c70[3] != 3) {
            FUN_001297c8(buf, s_4031e0, 1);
            FUN_001a3f30(buf, 0x1ccf500, 0x42000);
            g_1cb0c80 = 0x1ccf500;
            g_unk_1cb0c70[3] = 3;
        }
        break;
    case 4:
        if (g_unk_1cb0c70[3] != 4) {
            FUN_001297c8(buf, s_4031e0, 2);
            FUN_001a3f30(buf, 0x1ccf500, 0x42000);
            g_1cb0c80 = 0x1ccf500;
            g_unk_1cb0c70[3] = 4;
        }
        break;
    case 7:
        if (g_unk_1cb0c70[3] != 7) {
            FUN_001297c8(buf, s_4031e0, 3);
            FUN_001a3f30(buf, 0x1ccf500, 0x42000);
            g_1cb0c80 = 0x1ccf500;
            g_unk_1cb0c70[3] = 7;
        }
        break;
    case 9:
        if (g_unk_1cb0c70[9] != 9) {
            FUN_001297c8(buf, s_4031e0, 3);
            FUN_001a3f30(buf, 0x1ccf500, 0x42000);
            g_1cb0c80 = 0x1ccf500;
            g_unk_1cb0c70[9] = 9;
        }
        break;
    case 5:
        if (g_unk_1cb0c70[9] != 5) {
            FUN_001297c8(buf, s_4031e0, 2);
            FUN_001a3f30(buf, 0x1ccf500, 0x42000);
            g_1cb0c80 = 0x1ccf500;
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
            FUN_001a3f30(buf, 0x1011480, 0x21000);
            g_unk_1cb0c70[10] = a;
        }
        break;
    case 11:
        FUN_001a3f30(s_403250, 0x1ccf500, 0x21000);
        if (a < 20) {
            FUN_001297c8(buf, s_403210, a + 1);
        } else {
            FUN_001297c8(buf, s_403230, a + 1);
        }
        FUN_001a3f30(buf, 0x1cef900, 0x21000);
        break;
    case 12:
        if (a == 2) {
            FUN_001297c8(buf, s_4031e0, a + 4);
            FUN_001a3f30(buf, 0x105e880, 0xa5000);
            FUN_003019d0(2, 0x105e880);
            FUN_003019d0(3, 0x105e880 + 0x20400);
            g_unk_1cb0c70[12] = a;
        } else {
            FUN_001297c8(buf, s_4031e0, a + 4);
            FUN_001a3f30(buf, 0x105e880, 0x42000);
            FUN_00127120(0xf90480, 0x105e880, 0x40800);
            g_unk_1cb0c70[12] = a;
        }
        break;
    default:
        break;
    }
}
