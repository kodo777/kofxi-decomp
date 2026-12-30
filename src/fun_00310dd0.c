#include "symbols.h"

extern void scene_gotoNext(int a);
extern void side_releaseMemberCharRes(void *p, int a);
extern void debug_nameStub(void *p);
extern char D_1D11508[], g_3d0a18[];
extern int g_1d4d910;
extern char g_9bd9d8;

/* scene_GamePlayNextRoundLoop 0x310DD0, 704 bytes */
/* desc: Resets systems and reloads character resources over several frames before the next round. */
void scene_GamePlayNextRoundLoop(int arg0)
{
    int i, j;
    int *p;
    int *q;

    g_9bd9d0 = 0xFF;
    gfx_setFadeColors(0, 0, 0);
    switch (g_1d4d910) {
    case 0:
        scene_resetSystems();
        file_resetAsyncLoad();
        g_1d4d910 += 1;
        break;
    case 1:
        file_freeExtraBlocks();
        file_freeGamePlayBuffers();
        FUN_0017dbb0();
        fx_resetScreenDimState();
        file_freeCharRes(0x30);
        heap_freeAndClear((int *)&g_411d10);
        heap_freeAndClear((int *)D_1D11508);
        g_1d4d910 += 1;
        break;
    case 2:
        side_releaseMemberCharRes(&g_sides[0].member[0], 0);
        side_releaseMemberCharRes(&g_sides[0].member[1], 1);
        side_releaseMemberCharRes(&g_sides[0].member[2], 2);
        side_releaseMemberCharRes(&g_sides[1].member[0], 3);
        side_releaseMemberCharRes(&g_sides[1].member[1], 4);
        side_releaseMemberCharRes(&g_sides[1].member[2], 5);
        file_freePackSlot5();
        file_resetGamePlayBufferPtrs();
        file_freeCharRes(0x31);
        g_1d4d910 += 1;
        break;
    case 3:
        stage_releaseResources();
        FUN_00173890();
        debug_nameStub(g_3d0a18);
        file_freeLoadSlots();
        file_resetExtraBlocks();
        file_freePackSlot3();
        p = (int *)g_sides;
        for (i = 0; i < 4; i++) {
            p[25] = 0;
            p[26] = 0;
            p[27] = 0;
            p[30] = 0;
            p[80] = 0;
            p[28] = 0;
            p[31] = 0;
            p[81] = 0;
            p[29] = 0;
            p[32] = 0;
            p[82] = 0;
            p[36] = 0;
            p[42] = 0;
            p[37] = 0;
            p[43] = 0;
            p[38] = 0;
            p[44] = 0;
            p[39] = 0;
            p[45] = 0;
            p[40] = 0;
            p[46] = 0;
            p[41] = 0;
            p[47] = 0;
            j = 0;
            q = p;
            for (; j < 16; j += 8) {
                q[48] = 0;
                q[64] = 0;
                q[49] = 0;
                q[65] = 0;
                q[50] = 0;
                q[66] = 0;
                q[51] = 0;
                q[67] = 0;
                q[52] = 0;
                q[68] = 0;
                q[53] = 0;
                q[69] = 0;
                q[54] = 0;
                q[70] = 0;
                q[55] = 0;
                q[71] = 0;
                q += 8;
            }
            p += 146;
        }
        g_9bd9d8 = 0;
        g_1d4d910 += 1;
        break;
    case 4:
        scene_gotoNext(arg0);
        break;
    }
}
