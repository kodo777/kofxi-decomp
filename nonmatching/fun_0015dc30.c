/* NON-MATCHING best attempt: retry: best 99.9%: CODE IS 100.0% in objdiff; only make verify differs because the unit was started without --rodata, so the jump table is not owned. Next: fn.py start 0x15dc30 --rodata 0x3dd3e0 0x3dd40c (jtbl 11 x 4 bytes), then check, should MATCH as is. Case 2 fix: #pragma push / opt_propagation off / pop around the function AND init the short chain from an int temp (int z; z = 0; n = z; then g_9b4482 = ++n ...), which gives the target's move v0,zero + dsll32/dsra32 sext (89.9% -> 100% code). Using the case-4 loop counter i instead of a separate z swaps s0/s1 in case 4. */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define snd_loadBank FUN_0014bc30_shared_h
#define scene_WinQuoteDirectorLoop FUN_0015e0a0_shared_h
#define scene_WinQuoteCalcBonus FUN_0015e9e0_shared_h
#define file_loadDataToNewBlock FUN_0018e750_shared_h
#define heap_freeAndClear FUN_0018f420_shared_h
#define file_loadListStep FUN_0018f4b0_shared_h
#define file_createMesFontLoadTask FUN_0019b970_shared_h
#define file_createMesDataLoadTask FUN_0019be10_shared_h
#define debug_printHeapFree FUN_001a58d0_shared_h
#define gfx_requestTexUploadStub FUN_003036d0_shared_h
#include "symbols.h"
#undef snd_loadBank
#undef scene_WinQuoteDirectorLoop
#undef scene_WinQuoteCalcBonus
#undef file_loadDataToNewBlock
#undef heap_freeAndClear
#undef file_loadListStep
#undef file_createMesFontLoadTask
#undef file_createMesDataLoadTask
#undef debug_printHeapFree
#undef gfx_requestTexUploadStub

extern unsigned char g_9b4130;
extern unsigned char g_9b4172, g_9b4173, g_9b4174;
extern int g_9b4108, g_9b4110, g_9b4114, g_9b4118, g_9b411c, g_9b4120;
extern int g_9b4188, g_9b4194, g_9b41a0, g_9b41ac, g_9b41b8;
extern short g_9b4480, g_9b4482, g_9b4484, g_9b4486, g_9b4488, g_9b448a;
extern int g_360d74;
extern char s_3dd360[], s_3dd370[], s_3dd380[], s_3dd3a0[], s_3dd3c0[];
extern char s_360d70[], s_360d80[], s_360f90[], s_361ce8[], s_361cf0[];

extern void scene_WinQuoteCalcBonus(void);
extern void fillFloatRamp(unsigned short lo, unsigned short hi, float a, float b);
extern int file_loadDataToNewBlock(char *);
extern int FUN_001983b0(int);
extern void heap_freeAndClear(int *);
extern void gfx_requestTexUploadStub(char *);
extern int gfx_isTexUploadDone(void);
extern void director_resetBanks(void);
extern int file_loadListStep(char *, int);
extern void FUN_003221b0(int, int, char *, char *, char *, int, int);
extern void file_resetLoadStatus(void);
extern void file_createMesFontLoadTask(void);
extern signed char FUN_0019c100(void);
extern void file_createMesDataLoadTask(int);
extern void snd_loadBank(int);
extern void debug_printHeapFree(void);
extern void scene_WinQuoteDirectorLoop(int);

/* FUN_0015dc30 0x15DC30, 1136 bytes */
#pragma push
#pragma opt_propagation off
void FUN_0015dc30(int p)
{
    int h;
    char buf1[76];
    char buf2[32];
    int i;
    short n;
    int z;

    switch (g_9b4130) {
    case 0:
        scene_WinQuoteCalcBonus();
        fillFloatRamp(1, 100, 0.0f, 0.5f);
        g_9b4130++;
    case 1:
        h = file_loadDataToNewBlock(s_3dd360);
        g_9b4110 = FUN_001983b0(h);
        heap_freeAndClear(&h);
        FUN_001297c8(buf1, s_3dd370, g_stageId);
        h = file_loadDataToNewBlock(buf1);
        g_9b4114 = FUN_001983b0(h);
        heap_freeAndClear(&h);
        FUN_001297c8(buf2, s_3dd380, g_9b4174);
        h = file_loadDataToNewBlock(buf2);
        g_9b4118 = FUN_001983b0(h);
        heap_freeAndClear(&h);
        FUN_001297c8(buf2, s_3dd3a0, g_9b4173);
        h = file_loadDataToNewBlock(buf2);
        g_9b411c = FUN_001983b0(h);
        heap_freeAndClear(&h);
        FUN_001297c8(buf2, s_3dd3c0, g_9b4172);
        h = file_loadDataToNewBlock(buf2);
        g_9b4120 = FUN_001983b0(h);
        heap_freeAndClear(&h);
        g_9b4130++;
        break;
    case 2:
        g_9b4480 = 0;
        g_9b4188 = g_9b4110;
        z = 0;
        n = z;
        g_9b4482 = ++n;
        g_9b4194 = g_9b4114;
        g_9b4484 = ++n;
        g_9b41a0 = g_9b4118;
        g_9b4486 = ++n;
        g_9b41ac = g_9b411c;
        g_9b4488 = ++n;
        g_9b41b8 = g_9b4120;
        g_9b448a = ++n;
        g_360d74 = n;
        gfx_requestTexUploadStub(s_360d70);
        file_resetLoadStatus();
        g_9b4130++;
        break;
    case 3:
        if (gfx_isTexUploadDone()) {
            director_resetBanks();
            file_clearLoadBuffers();
            g_9b4130++;
        }
        break;
    case 4:
        if (file_loadListStep(s_361ce8, 1)) {
            int *q = g_9bbb70;
            i = 0;
            do {
                FUN_003221b0(*q, 0, s_360d70, s_360d80, s_360f90, 0, 0);
                q++;
            } while (++i == 0);
            file_clearLoadBuffers();
            g_9b4130++;
        }
        break;
    case 5:
        if (file_loadListStep(s_361cf0, 1)) {
            g_9b4108 = g_9bbb70[0];
            file_clearLoadBuffers();
            g_9b4130++;
        }
        break;
    case 6:
        file_createMesFontLoadTask();
        g_9b4130++;
    case 7:
        if (FUN_0019c100() == 1)
            g_9b4130++;
        break;
    case 8:
        file_createMesDataLoadTask(0);
        g_9b4130++;
    case 9:
        if (FUN_0019c100() == 1)
            g_9b4130++;
        break;
    case 10:
        snd_loadBank(1);
        g_9b4130 = 0;
        debug_printHeapFree();
        scene_change(scene_WinQuoteDirectorLoop, p);
        break;
    }
}
#pragma pop
