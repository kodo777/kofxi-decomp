/* NON-MATCHING best attempt: best 99.5%: only case-1 compare of 1st switch (target li v0,1/beq, ours reuses a0=1 with beql delay slot) and objdiff t0/a4 naming differ; tried: case order reversed (0,9,1,2,7,8), goto clear tail, 3-arg 1a3420(..,8), FUN_0014d0e0(g_9e9738) (worse) */
#include "symbols.h"
#include "challenge.h"

extern unsigned char g_9e9730;

void FUN_0033ba50(void), FUN_00337e70(void), FUN_0033c510(void), FUN_003070a0(void), FUN_00306830(void), FUN_003061f0(void), FUN_00305df0(void);
#define D_33BA50 ((void *)FUN_0033ba50)
#define D_337E70 ((void *)FUN_00337e70)
#define D_33C510 ((void *)FUN_0033c510)
#define D_3070A0 ((void *)FUN_003070a0)
#define D_306830 ((void *)FUN_00306830)
#define D_3061F0 ((void *)FUN_003061f0)
#define D_305DF0 ((void *)FUN_00305df0)
extern char D_00403298[];
void FUN_0014d0e0(int a);
int FUN_001a3420(int a, int b, int c);
void FUN_00339930(int a);
void FUN_003059e0(void *a);
void FUN_00305a00(void);
void FUN_00330330(void);
void task_create(void *a, void *b, int c, int d, int e);

/* FUN_003054d0 0x3054D0, 1040 bytes */
void FUN_003054d0(void)
{
    if (g_gameMode != 8) {
        FUN_0014d0e0(g_gameMode);
    }
    if (g_9bd590 == 0 && g_9e9738 == 0) {
        g_9e9738 = 1;
        if (g_gameMode == 8) {
            if (g_9e95c8 != 0) {
                g_9e9738 = 0;
            }
            switch (g_9e95c0) {
            case 0:
                if (FUN_001a3420(g_9e9748, 0, 8) == 0 && g_1d11d40 != 0) {
                    g_9e9738 = 0;
                }
                FUN_00339930(0);
                FUN_003059e0(D_337E70);
                break;
            case 9:
                FUN_003059e0(D_33C510);
                g_1dde818 = 0;
                break;
            case 1:
                FUN_0014d0e0(1);
                g_9e9730 = 0;
                FUN_003059e0(D_3070A0);
                break;
            case 2:
                FUN_0014d0e0(1);
                g_9e9730 = 1;
                FUN_003059e0(D_3070A0);
                break;
            case 7:
                g_9e9730 = 0;
                *(int *)&g_1dde8e8 = 0;
                g_9e9738 = 0;
                task_create(D_33BA50, D_00403298, 0, 0, 0);
                g_9bd590 = 1;
                break;
            case 8:
                g_9e9730 = 1;
                *(int *)&g_1dde8e8 = 0;
                g_9e9738 = 0;
                task_create(D_33BA50, D_00403298, 0, 0, 0);
                g_9bd590 = 1;
                break;
            default:
                FUN_00339930(0);
                FUN_003059e0(D_337E70);
                break;
            }
            goto clear;
        } else {
            switch (g_9e95c0) {
            case 1:
                g_9e9730 = 0;
                FUN_003059e0(D_3070A0);
                return;
            case 2:
                g_9e9730 = 1;
                FUN_003059e0(D_3070A0);
                return;
            default:
                g_9e9730 = 0;
                switch (g_gameMode) {
                case 14:
                    if (g_9bea2e == 8) {
                        g_9e9730 = 1;
                    }
                    FUN_003059e0((void *)FUN_00305a00);
                    break;
                case 1:
                case 3:
                case 5:
                    if (FUN_001a3420(1, 0, 8) != 0) {
                        g_9e9730 = 1;
                    }
                    FUN_003059e0(D_306830);
                    break;
                case 7:
                    if (g_challenge.b0b != 0) {
                        g_9e9738 = 0;
                        return;
                    }
                    if (FUN_001a3420(1, 0, 8) != 0) {
                        g_9e9730 = 1;
                    }
                    FUN_003059e0(D_3061F0);
                    break;
                default:
                    if (FUN_001a3420(1, 0, 8) != 0 &&(g_9bdb10 & 2)) {
                        g_9e9730 = 1;
                    }
                    FUN_003059e0(D_305DF0);
                    break;
                }
                *(int *)&g_1dde8e8 = 0;
                g_1dde8f0 = 0;
                g_1dde818 = 0;
                FUN_00330330();
            clear:
                g_9bea22 &= 0xFFF7;
                g_9bea2e &= 0xFFF7;
                break;
            }
        }
    }
}
