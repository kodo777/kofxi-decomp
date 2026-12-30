#include "symbols.h"

extern signed char g_9bcf28;
extern int g_9bcf30;
extern int g_9bcf40;
extern int g_365ba8;
extern float g_365bb8;
extern char s_365bb0[];
extern char s_364e38[];
extern char s_364e40[];
extern int g_9bbb70[];
extern void director_resetBanks(float *p);
extern int file_unpackLzToNewBlock(int a);
extern void file_resetLoadStatus(void);
extern int gfx_isTexUploadDone(float *p);
extern void director_registerSpriteBank(int a, int b, char *c, char *d, char *e, int f, int g);

/* scene_Id30ALoadTask 0x193AC0, 400 bytes */
/* desc: Task created by scene 0x30A that loads its resources and file, then switches to the fade state. */
void scene_Id30ALoadTask(int arg)
{
    int t;
    float f = g_365bb8;

    float *p = &f;
    int s = g_9bcf28;

    switch (s) {
    case 0:
        g_9bcf30 = 0;
        director_resetBanks(p);
        g_9bcf28 = 0x10;
    case 0x10:
        t = file_loadDataToNewBlock((void *)g_365ba8);
        g_9bcf30 = file_unpackLzToNewBlock(t);
        heap_freeAndClear(&t);
        g_9bcf28 = 0x20;
        break;
    case 0x20:
        g_9bcf40 = g_9bcf30;
        g_9bcf28 = 0x21;
    case 0x21:
        gfx_requestTexUploadStub(s_365bb0);
        file_resetLoadStatus();
        g_9bcf28 = 0x22;
        file_clearLoadBuffers();
        break;
    case 0x22:
        if (gfx_isTexUploadDone(p))
            g_9bcf28 = 0x30;
        break;
    case 0x30:
        if (file_loadListStep((int *)p, 1)) {
            director_registerSpriteBank(g_9bbb70[0], 0, s_365bb0, s_364e38, s_364e40, 0, 0);
            g_9bcf28 = 0;
            file_clearLoadBuffers();
            scene_change((SceneFn)scene_Id30AFadeLoop, arg);
        }
        break;
    }
}
