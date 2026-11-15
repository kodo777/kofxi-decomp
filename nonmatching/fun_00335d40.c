/* NON-MATCHING best attempt: best 98.2%: only case 2 differs; target fills bne delay slot with the sw of g_1dde808 (bne a0,a1; sw) where ours emits bnel with duplicated dsll32; tried int r local, chained assignment. Layout: switch cases ordered 100,0,1,2,3,4,5 in source, task_create(fn,str,0,0,0), g818++ before call, callbacks as FUN_ fn ptrs. unit also needs calib row 0x335d70 FUN_00335d70, --rodata 0x4049b0 0x4049d0 */
#include "symbols.h"

typedef struct { int a, b, c; } E12;
extern E12 g_3d2290[];
extern char s_404648[];
extern signed char g_9cb288;
extern void FUN_00302ae0(void *, int, int);
extern void FUN_0032fcd0(void);
extern void FUN_0032ff70(void *, int, int, int, int, int);
extern void FUN_00330010(void *, int, int, int, int, int);
extern short FUN_001a3420(int, int, int);
extern int FUN_00336520(int, int);
extern int FUN_003367c0(int);
extern void FUN_0014e3f0(int, int);
extern void FUN_003361d0();
extern void FUN_003363a0();
extern void FUN_00331760();
extern void FUN_002fec10();
extern void FUN_002ff1f0();
extern void task_create(void *, void *, int, int, int);

void FUN_00335d40(int a, int b, unsigned short i)
{
    FUN_00302ae0(&g_3d2290[i + 17], a, b);
}

void FUN_00335d70(void)
{
    switch (g_1dde818) {
    case 100:
        FUN_0032fcd0();
        g_1dde818 = 1;
        break;
    case 0:
        FUN_0032fcd0();
        g_1dde808 = 0;
        g_1dde818++;
        break;
    case 1:
        if ((g_1dde7d0 & 3) == 0) {
            if (g_1dde7c8 < 6) {
                switch (g_1dde7c8) {
                case 0:
                    FUN_0032ff70((void *)FUN_003361d0, 1, (signed char)g_1dde7c8, 640, 64, 352);
                    g_1dde7c8++;
                    break;
                case 1:
                case 2:
                case 3:
                    FUN_0032ff70((void *)FUN_003361d0, 0, (signed char)g_1dde7c8, -512, 176 + (g_1dde7c8 - 1) * 32, 320);
                    g_1dde7c8++;
                    break;
                case 4:
                    FUN_00330010((void *)FUN_003361d0, 0, (signed char)g_1dde7c8, -512, 384, 192);
                    g_1dde7c8++;
                    break;
                case 5:
                    FUN_0032ff70((void *)FUN_003361d0, 1, 5, 640, 400, 480);
                    g_1dde7c8++;
                    break;
                }
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            g_1dde810 = 0;
            task_create((void *)FUN_003363a0, s_404648, 0, 0, 0);
        }
        g_1dde7d0++;
        break;
    case 2: {
        short pad = FUN_001a3420(2, 0, 0);
        int r;
        g_1dde808 = r = (signed char)FUN_00336520(*(signed char *)&g_1dde808, 4);
        if (r == 2) {
            g_9cb288 = FUN_003367c0(g_9cb288);
        }
        if (pad & 0x2000) {
            switch (g_1dde808) {
            case 0:
                FUN_0014e3f0(294, 0);
                g_1dde818 = 4;
                break;
            case 1:
                FUN_0014e3f0(294, 0);
                g_1dde818 = 5;
                break;
            case 3:
                FUN_0014e3f0(294, 0);
                g_1dde818 = 3;
                break;
            }
        } else if (pad & 1) {
            g_9cb288 = 0;
            FUN_0014e3f0(294, 0);
        } else if (pad & 0x4000) {
            FUN_0014e3f0(318, 0);
            g_1dde818 = 3;
        }
        break;
    }
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380((int)FUN_00331760);
            g_1dde820 = 1;
            g_1dde818 = 0;
            g_1dde800 = 6;
            g_1dde7f8 = 0;
        }
        break;
    case 4:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156350((int)FUN_002fec10, (SceneFn)FUN_00335d70);
            g_1dde818 = 100;
        }
        break;
    case 5:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156350((int)FUN_002ff1f0, (SceneFn)FUN_00335d70);
            g_1dde818 = 100;
        }
        break;
    }
}
