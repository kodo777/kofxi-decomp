#include "symbols.h"

extern short g_1dcf2a8;
extern char s_3d16b8[];
extern int g_3d1630[9];  /* 0x3D1630 */
extern int g_3d1660[9];   /* 0x3D1660 */
extern int g_3d1690[9];   /* 0x3D1690 */
extern char s_3d16c0[];   /* 0x3D16C0 */
extern unsigned short g_3d16c4;   /* 0x3D16C4 */
extern short g_3d16ca;    /* 0x3D16CA */
extern int g_1dcf2b0[9];/* 0x1DCF2B0 */
extern char g_1dcf2e0[];  /* 0x1DCF2E0, 9 x 12 bytes */
extern char g_1dcf0a0[];
extern int file_unpackLzToNewBlock(int a);
extern void gfx_loadTextureStub(char *a, int b, int c, int d);
extern void director_resetBanks(void);
extern int gfx_isTexUploadDone(void);
extern void FUN_003225e0(int a, int b, char *c, int d, int e);

/* scene_HowToDirectorTask 0x329960, 1072 bytes */
/* desc: Task function of HowToDirector that loads the how-to data and files. */
void scene_HowToDirectorTask(int a)
{
    unsigned int i;
    int *pw;
    short *ps;
    int j;
    int t;
    int *p;
    int w1[3] = { 0x4044d0, 0x4044f0, 0x404510 };
    int w0[4] = { 0x404530, 0x404550, 0x404560, 0x404570 };
    short sh4[4] = { 0x80, 0x100, 0x200, 0x300 };
    short tbl9[9] = { 0, 16, 48, 32, 16, 16, 8, 32, 32 };

    switch (g_1dcf2a8) {
    case 0:
        gfx_setFadeColors(0, 0, 0);
        p = g_1dcf2b0;
        i = 0;
        do {
            i++;
            *p = 0;
            p++;
        } while (i < 9);
        director_resetBanks();
        g_1dcf2a8 = 16;
    case 16:
        for (i = 0; i < 9; i++) {
            switch (g_settings.b07) {
            case 0:
                t = file_loadDataToNewBlock((void *)g_3d1630[i]);
                break;
            case 1:
                t = file_loadDataToNewBlock((void *)g_3d1660[i]);
                break;
            case 2:
                t = file_loadDataToNewBlock((void *)g_3d1690[i]);
                break;
            default:
                t = file_loadDataToNewBlock((void *)g_3d1630[i]);
                break;
            }
            g_1dcf2b0[i] = file_unpackLzToNewBlock(t);
            heap_freeAndClear(&t);
        }
        g_1dcf2a8 = 32;
        return;
    case 32:
        for (i = 0; i < 9; i++) {
            gfx_loadTextureStub(g_1dcf2e0 + i * 12, g_1dcf2b0[i], i + 16, 0x40800000);
        }
        g_1dcf2a8 = 33;
    case 33:
        gfx_requestTexUploadStub(s_3d16b8);
        file_resetLoadStatus();
        g_1dcf2a8 = 34;
        g_9bbb70[0] = 0;
        g_9bbb70[1] = 0;
        g_9bbb70[2] = 0;
        return;
    case 34:
        if (gfx_isTexUploadDone()) {
            for (i = 0; i < 9; i++) {
                heap_freeAndClear((int *)&g_1dcf2b0[i]);
            }
            j = 0;
            pw = w0;
            ps = sh4;
            for (; j < 4; j++) {
                gfx_registerImageStub((char *)*pw, s_3d16c0);
                gfx_setPaletteFormatStub(g_3d16c4);
                gfx_uploadPaletteStub(*ps, g_3d16ca, g_1dcf0a0);
                pw++;
                ps++;
            }
            gfx_bindTextureStub(s_3d16b8);
            for (i = 0; i < 9; i++) {
                gfx_setPaletteBankStub(i, tbl9[i]);
            }
            g_1dcf2a8 = 48;
        }
        break;
    case 48:
        switch (g_settings.b07) {
        case 0:
            p = &w1[0];
            break;
        case 1:
            p = &w1[1];
            break;
        case 2:
            p = &w1[2];
            break;
        default:
            p = &w1[0];
            break;
        }
        if (file_loadListStep(p, 1)) {
            FUN_003225e0(g_9bbb70[0], 0, s_3d16b8, 0, 0);
            g_1dcf2a8 = 0;
            file_clearLoadBuffers();
            scene_change((SceneFn)scene_HowToDirectorLoop, a);
        }
        return;
    }
}
