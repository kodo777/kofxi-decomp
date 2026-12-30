#include "symbols.h"
extern void scene_CntDemoBDirectorLoop(int p);
extern int g_9b4850;
extern int g_9b4858;
extern int g_9b4860;
extern int g_9b4870;
extern int g_9b4874;
extern int g_9b4888;
extern int g_9b4894;
extern int g_363418;
extern int g_36341c;
extern float g_3635c8;
extern char s_363420[];
extern char s_363340[];
extern char s_363350[];
extern unsigned char g_9bdad0;
extern char g_9b4868;
/* scene_ContinueRelease 0x171160, 80 bytes */
extern int g_9b4828;
extern int g_9b4838;
extern int g_9b483c;
extern int g_9b4848;
extern int g_3635b0;
extern int D_9BBB74;
extern char s_3635b8[];
extern char s_3635c0[];
extern char s_363428[];
extern char s_363430[];
extern int file_unpackLzToNewBlock(int a);
extern void file_resetLoadStatus(void);
extern void director_resetBanks();
extern int gfx_isTexUploadDone(void);
extern void director_registerSpriteBank(int a, int b, char *c, char *d, char *e, int f, int g);
int director_isCtrlDone(int a, int b);
unsigned short pad_getSlotInput(int a, int b);
extern void debug_nameStub(char *s);
void scene_ContinueDirectorTask(int p);
void scene_ContinueCountdownLoop(int arg);
void scene_ContinueRelease(void);
void scene_CntDemoBDirectorTask(int p);

/* scene_ContinueDirectorTask 0x170CB0, 528 bytes */
/* desc: cntDemoDirector task of scene_Continue; loads data then advances */
void scene_ContinueDirectorTask(int p)
{
    int tmp;
    float f = g_3635c8;
    float *pf = &f;
    int st = g_9b4850;

    switch (st) {
    case 0:
        g_9b4870 = 0;
        g_9b4874 = 0;
        director_resetBanks(pf);
        g_9b4860 = 0x14;
        g_9b4858 = 0;
        g_9b4850 = 0x10;
    case 0x10:
        tmp = file_loadDataToNewBlock((void *)g_363418);
        g_9b4870 = file_unpackLzToNewBlock(tmp);
        heap_freeAndClear(&tmp);
        g_9b4850 = 0x11;
        return;
    case 0x11:
        tmp = file_loadDataToNewBlock((void *)g_36341c);
        g_9b4874 = file_unpackLzToNewBlock(tmp);
        heap_freeAndClear(&tmp);
        g_9b4850 = 0x20;
        return;
    case 0x20:
        g_9b4888 = g_9b4870;
        g_9b4894 = g_9b4874;
        g_9b4850 = 0x21;
    case 0x21:
        gfx_requestTexUploadStub(s_363420);
        file_resetLoadStatus();
        g_9b4850 = 0x22;
        g_9bbb70[0] = 0;
        g_9bbb70[1] = 0;
        g_9bbb70[2] = 0;
        return;
    case 0x22:
        if (gfx_isTexUploadDone() != 0) {
            g_9b4850 = 0x30;
        }
        break;
    case 0x30:
        if (file_loadListStep((int *)pf, 1) != 0) {
            director_registerSpriteBank(g_9bbb70[0], 0, s_363420, s_363340, s_363350, 0, 0);
            g_9b4850 = 0;
            file_clearLoadBuffers();
            scene_change(scene_ContinueCountdownLoop, p);
        }
        return;
    }
}
/* scene_ContinueCountdownLoop 0x170EC0, 672 bytes */
/* desc: director step counting down from 20, hurried by button presses */
void scene_ContinueCountdownLoop(int arg)
{
    unsigned char i;
    int s;
    unsigned short pad;

    for (i = 0; i < g_9bdaa0; i++) {
        if (g_9bdb00 & (1 << (unsigned char)i)) {
            s = (unsigned char)i;
        }
    }
    switch (g_9b4850) {
    case 0:
        side_setReady();
        side_clearReady((unsigned char)s);
        gfx_setFadeColors(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        director_resetSlots();
        director_createCtrlTask(0, 1, 0);
        g_9b4850 = 1;
        break;
    case 1:
        if (director_isCtrlDone(0, 0) != 0) {
            director_killAllTasks();
            g_9b4850 = 0x10;
    case 0x10:
            pad = pad_getSlotInput(s, 2);
            if (g_9bdad0 & (1 << s)) {
                g_9b4858 = 0;
                g_9b4860 = 20;
            }
            if ((pad & 0x1F00) && g_9b4860 < 18) {
                g_9b4858 = 0;
                g_9b4860 = g_9b4860 - 1;
            }
            if (g_9b4858 >= 60) {
                g_9b4858 = 0;
                g_9b4860 = g_9b4860 - 1;
            }
            if (g_9b4860 < 0) {
                director_killAllTasks();
                g_9b4850 = 0x20;
                g_9b4860 = 0;
                goto l20;
            }
            if (g_9b4858 == 0) {
                director_killAllTasks();
                director_resetSlots();
                director_createCtrlTask(1, 1, 0);
            }
            g_9b4858 = g_9b4858 + 1;
        }
        break;
    case 0x20:
    l20:
        snd_startFade0();
        director_resetSlots();
        director_createCtrlTask(2, 1, 0);
        g_9b4850 = 0x21;
        break;
    case 0x21:
        if (director_isCtrlDone(2, 0) != 0) {
            g_9b4850 = 0x30;
        }
        break;
    case 0x30:
        g_9b4868 = 1;
        break;
    }
}
/* desc: frees the continue director's buffers before the next scene */
void scene_ContinueRelease(void)
{
    task_initPool();
    debug_nameStub(s_363420);
    file_freeExtraBlocks();
    heap_freeAndClear(&g_9b4870);
    heap_freeAndClear(&g_9b4874);
}
/* scene_CntDemoBDirectorTask 0x1711B0, 464 bytes */
/* desc: cntDemoDirector task created by scene_CntDemoB */
void scene_CntDemoBDirectorTask(int p)
{
    int tmp;
    int i;
    int *q;

    switch (g_9b4828) {
    case 0:
        g_9b4838 = 0;
        g_9b483c = 0;
        director_resetBanks(0x30);
        g_9b4828 = 0x10;
    case 0x10:
        tmp = file_loadDataToNewBlock((void *)g_3635b0);
        g_9b4838 = file_unpackLzToNewBlock(tmp);
        heap_freeAndClear(&tmp);
    case 0x20:
        g_9b4848 = g_9b4838;
        g_9b4828 = 0x21;
    case 0x21:
        gfx_requestTexUploadStub(s_3635c0);
        file_resetLoadStatus();
        g_9b4828 = 0x22;
        g_9bbb70[0] = 0;
        D_9BBB74 = 0;
        return;
    case 0x22:
        if (gfx_isTexUploadDone() != 0) {
            g_9b4828 = 0x30;
            file_resetLoadStatus();
            file_clearLoadBuffers();
            director_resetBanks();
        }
        return;
    case 0x30:
        if (file_loadListStep((int *)s_3635b8, 1) != 0) {
            q = g_9bbb70;
            i = 0;
            do {
                director_registerSpriteBank(*q, 0, s_3635c0, s_363428, s_363430, 0, 0);
                q++;
            } while (++i == 0);
            file_clearLoadBuffers();
            g_9b4828 = 0;
            scene_change(scene_CntDemoBDirectorLoop, p);
        }
        return;
    }
}
