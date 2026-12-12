/* NON-MATCHING best attempt: best 99.4%: case 10 now matches: file_loadDataFile(buf, (char *)(int)D_01011480, 0x21000) gives target order addiu a1 before addiu a0,sp,0x30 (same (char*)(int) trick as case 12). Only case 1 left (11 words, regs only): g_1cb0c80 = D_00E2D880 + g_3d1870[g_1dde820]*0x20400 allocates base a0/table a1/idx a2, target table a0/idx a1/base a2 (result coalesced with product). Tried with no change: operand order product+base, &D_00E2D880[idx*0x20400], int temp for product, unsigned char *t = &g_3d1870[idx] temp, char *p = D_01011480 for case 10. Untried for case 1: (char *)(int)D_00E2D880 base cast, 2D array type, permuter (regs only). */
#include "symbols.h"

extern void file_loadDataFile(char *name, char *dst, int size);
extern void gfx_loadTextureSlot(int a, char *b);
extern int scene_GalleryIsAllUnlocked();
extern void stage_loadMenuBg(char *s);
extern void FUN_00127120(char *a, char *b, int c);

extern char D_00D6D880[], D_00E2D880[], g_1ccf500[], D_01CEF900[];
extern char D_01011480[], D_00F90480[], D_0105E880[];

extern unsigned char D_01CB0C7C;

/* FUN_00301ae0 0x301AE0, 1264 bytes */
void FUN_00301ae0(unsigned char a, unsigned char mode)
{
    char buf[32];
    char *p;

    switch (mode) {
    case 0:
        if ((g_9bec80 & 0x3fff) == 0x3fff) {
            if (scene_GalleryIsAllUnlocked()) {
                a = 1;
            }
        }
        if (g_unk_1cb0c70[0] != a) {
            FUN_001297c8(buf, s_4031d0, a);
            file_loadDataFile(buf, D_00D6D880, 0x60000);
            g_1cb0c90 = (int)D_00D6D880;
            g_unk_1cb0c70[0] = a;
        }
        break;
    case 1:
        if (g_unk_1cb0c70[1] != a) {
            FUN_001297c8(buf, s_4031e0, a);
            file_loadDataFile(buf, D_00E2D880, 0x231000);
            g_unk_1cb0c70[1] = a;
        }
        {
            unsigned char *t = &g_3d1870[g_1dde820];
            g_1cb0c80 = (int)(D_00E2D880 + *t * 0x20400);
        }
        break;
    case 3:
        if (g_unk_1cb0c70[3] != 3) {
            FUN_001297c8(buf, s_4031e0, 1);
            file_loadDataFile(buf, g_1ccf500, 0x42000);
            g_1cb0c80 = (int)g_1ccf500;
            g_unk_1cb0c70[3] = 3;
        }
        break;
    case 4:
        if (g_unk_1cb0c70[3] != 4) {
            FUN_001297c8(buf, s_4031e0, 2);
            file_loadDataFile(buf, g_1ccf500, 0x42000);
            g_1cb0c80 = (int)g_1ccf500;
            g_unk_1cb0c70[3] = 4;
        }
        break;
    case 7:
        if (g_unk_1cb0c70[3] != 7) {
            FUN_001297c8(buf, s_4031e0, 3);
            file_loadDataFile(buf, g_1ccf500, 0x42000);
            g_1cb0c80 = (int)g_1ccf500;
            g_unk_1cb0c70[3] = 7;
        }
        break;
    case 9:
        if (g_unk_1cb0c70[9] != 9) {
            FUN_001297c8(buf, s_4031e0, 3);
            file_loadDataFile(buf, g_1ccf500, 0x42000);
            g_1cb0c80 = (int)g_1ccf500;
            g_unk_1cb0c70[9] = 9;
        }
        break;
    case 5:
        if (g_unk_1cb0c70[9] != 5) {
            FUN_001297c8(buf, s_4031e0, 2);
            file_loadDataFile(buf, g_1ccf500, 0x42000);
            g_1cb0c80 = (int)g_1ccf500;
            g_unk_1cb0c70[9] = 5;
        }
        break;
    case 6:
        stage_loadMenuBg(s_4031f8);
        break;
    case 10:
        if (g_unk_1cb0c70[10] != a) {
            if (a < 20) {
                FUN_001297c8(buf, s_403210, a + 1);
            } else {
                FUN_001297c8(buf, s_403230, a + 1);
            }
            file_loadDataFile(buf, (char *)(int)D_01011480, 0x21000);
            g_unk_1cb0c70[10] = a;
        }
        break;
    case 11:
        file_loadDataFile(s_403250, g_1ccf500, 0x21000);
        if (a < 20) {
            FUN_001297c8(buf, s_403210, a + 1);
        } else {
            FUN_001297c8(buf, s_403230, a + 1);
        }
        file_loadDataFile(buf, D_01CEF900, 0x21000);
        break;
    case 12:
        if (a == 2) {
            FUN_001297c8(buf, s_4031e0, a + 4);
            p = (char *)(int)D_0105E880;
            file_loadDataFile(buf, p, 0xa5000);
            gfx_loadTextureSlot(2, p);
            gfx_loadTextureSlot(3, p + 0x20400);
            D_01CB0C7C = a;
        } else {
            FUN_001297c8(buf, s_4031e0, a + 4);
            p = (char *)(int)D_0105E880;
            file_loadDataFile(buf, p, 0x42000);
            FUN_00127120(D_00F90480, p, 0x40800);
            D_01CB0C7C = a;
        }
        break;
    default:
        break;
    }
}
