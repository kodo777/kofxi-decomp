#include "symbols.h"
extern int gfx_isTexUploadDone();
extern char s_3d0c60[];
extern char s_403e00[];

/* scene_GamePlayLoadScreenStep 0x3206D0, 464 bytes */
/* desc: Runs one step of loading PACK\LOAD.GRC and setting up the loading screen, returning 1 when finished. */
int scene_GamePlayLoadScreenStep(void)
{
    int i;
    switch (g_1dc03f0) {
    case 0:
        file_clearLoadBuffers();
        g_1dc03f0 = 0x10;
        g_1dc0390 = 0;
    case 0x10:
        file_setPackSlot(3, file_loadFileToNewBlock(s_403e00, 0x100000));
        i = 0;
        do {
            g_1dc03f8[i] = file_getPackEntry(3, i + 1);
            i++;
        } while (i == 0);
        file_freeLoadSlots();
        g_1dc03f0 = 0x20;
        break;
    case 0x20:
        i = 0;
        do {
            g_1dc0400[i * 3 + 2] = g_1dc03f8[i];
            i++;
        } while (i == 0);
        g_1dc03f0 = 0x21;
    case 0x21:
        gfx_requestTexUploadStub(s_3d0c60);
        g_1dc03f0 = 0x22;
        break;
    case 0x22:
        if (gfx_isTexUploadDone()) {
            file_clearLoadBuffers();
            file_resetLoadStatus();
            g_1dc03f0 = 0x30;
        }
        break;
    case 0x30:
        director_registerSpriteBank(file_getPackEntry(3, 0), 0, s_3d0c60, s_3d0a20, s_3d0a30, 0, 0x180);
        file_clearLoadBuffers();
        g_1dc03f0 = 0x40;
        break;
    case 0x40:
        return 1;
    }
    return 0;
}
