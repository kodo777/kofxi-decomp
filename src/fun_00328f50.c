#include "symbols.h"

extern int g_1dcf058;
extern int g_1dcf078;
extern int g_1dcf080;
extern int g_1dcf084;
extern int g_3d1610;
extern float g_3d1620;
extern char s_3d1618[];
extern char s_3d0e00[];
extern char s_3d0e10[];
extern void director_resetBanks(float *);
extern int file_unpackLzToNewBlock(int);
extern void file_resetLoadStatus(void);
extern int gfx_isTexUploadDone(float *);
extern void director_registerSpriteBank(int, int, char *, char *, char *, int, int);

/* scene_GameOverDirectorTask 0x328F50, 416 bytes */
/* desc: First state of the director task created by scene_GameOver, which loads its data and files and then switches to the loop. */
void scene_GameOverDirectorTask(int arg)
{
    int v;
    float f;
    float *p;

    f = g_3d1620;
    p = &f;
    switch (g_1dcf058) {
    case 0:
        g_1dcf080 = 0;
        g_1dcf084 = 0;
        director_resetBanks(p);
        g_1dcf058 = 16;
    case 16:
        v = file_loadDataToNewBlock((void *)g_3d1610);
        g_1dcf080 = file_unpackLzToNewBlock(v);
        heap_freeAndClear(&v);
        g_1dcf058 = 32;
        return;
    case 32:
        g_1dcf078 = g_1dcf080;
        g_1dcf058 = 33;
    case 33:
        gfx_requestTexUploadStub(s_3d1618);
        file_resetLoadStatus();
        file_clearLoadBuffers();
        g_1dcf058 = 34;
        return;
    case 34:
        if (gfx_isTexUploadDone(p) != 0) {
            g_1dcf058 = 48;
        }
        break;
    case 48:
        if (file_loadListStep((int *)p, 1) != 0) {
            director_registerSpriteBank(g_9bbb70[0], 0, s_3d1618, s_3d0e00, s_3d0e10, 0, 0);
            g_1dcf058 = 0;
            file_clearLoadBuffers();
            scene_change((SceneFn)scene_GameOverDirectorLoop, arg);
            snd_loadBank(3);
        }
        return;
    }
}
