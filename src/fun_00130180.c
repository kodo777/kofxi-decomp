#include "symbols.h"

extern unsigned char g_4155c0;
extern int g_4155e4;
extern int g_4155f8;
extern int g_415604;
extern int s_35c430[];
extern char s_35c438[];
extern void fillFloatRamp(unsigned short lo, unsigned short hi, float a, float b);
extern int file_unpackLzToNewBlock();
extern void FUN_003225e0();
extern void director_resetBanks();
extern int gfx_isTexUploadDone();
extern void scene_AttractRankingPagesLoop(int);

/* scene_AttractRankingLoadTask 0x130180, 480 bytes */
/* desc: task created by scene_AttractRanking; loads two resources then changes to the page sequence */
void scene_AttractRankingLoadTask(int arg)
{
    int tmp;
    int i;

    switch (g_4155c0) {
    case 0:
        fillFloatRamp(1, 100, 0.0f, 0.5f);
        g_4155c0++;
    case 1:
        for (i = 0; i < 2; i++) {
            tmp = file_loadDataToNewBlock((void *)s_35c430[i]);
            g_4155e0[i] = file_unpackLzToNewBlock(tmp);
            heap_freeAndClear(&tmp);
        }
    case 2:
        g_4155f8 = g_4155e0[0];
        g_415604 = g_4155e4;
        g_4155c0++;
        break;
    case 3:
        gfx_requestTexUploadStub(s_35c428);
        g_4155c0++;
        break;
    case 4:
        if (gfx_isTexUploadDone()) {
            g_4155c0++;
            file_resetLoadStatus();
            file_clearLoadBuffers();
            director_resetBanks();
        }
        break;
    case 5:
        if (file_loadListStep((int *)s_35c438, 1)) {
            i = 0;
            do {
                FUN_003225e0(g_9bbb70[i], 0, s_35c428, 0, 0);
            } while (++i == 0);
            file_clearLoadBuffers();
            g_4155c0 = 0;
            scene_change(scene_AttractRankingPagesLoop, arg);
        }
        break;
    }
}
