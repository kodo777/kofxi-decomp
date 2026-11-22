/* NON-MATCHING best attempt: best 89.0%: only case 2 differs (short n chain stored to g_9b4480..448a, target keeps n unfolded: move v0,zero + dsll32/dsra32 16 + addiu each step, separate %hi/%lo per symbol). Retry 2026-11-22 tried unrolled-loop theory: for(n<5) with pointer-cast arrays (CW hoists base regs, 87%), real extern arrays short[6]/struct{int a,b,c}[5]/int[5] with short loop var, separate int i + short n (n++ in body or in for header): CW unrolls but constant-folds n fully (addiu x,zero,K), 87.2%. Not tried: n as a parameter-derived/non-constant start, volatile/global counter, permuter. Code below is the 89.0% version. */
#include "symbols.h"

extern unsigned char g_9b4130;
extern unsigned char g_9b4172, g_9b4173, g_9b4174;
extern int g_9b4108, g_9b4110, g_9b4114, g_9b4118, g_9b411c, g_9b4120;
extern int g_9b4188, g_9b4194, g_9b41a0, g_9b41ac, g_9b41b8;
extern short g_9b4480, g_9b4482, g_9b4484, g_9b4486, g_9b4488, g_9b448a;
extern int g_360d74;
extern char s_3dd360[], s_3dd370[], s_3dd380[], s_3dd3a0[], s_3dd3c0[];
extern char s_360d70[], s_360d80[], s_360f90[], s_361ce8[], s_361cf0[];

extern void FUN_0015e9e0(void);
extern void fillFloatRamp(unsigned short lo, unsigned short hi, float a, float b);
extern int FUN_0018e750(char *);
extern int FUN_001983b0(int);
extern void FUN_0018f420(int *);
extern void FUN_003036d0(char *);
extern int FUN_003036a0(void);
extern void FUN_00322030(void);
extern int FUN_0018f4b0(char *, int);
extern void FUN_003221b0(int, int, char *, char *, char *, int, int);
extern void FUN_00197ff0(void);
extern void FUN_0019b970(void);
extern signed char FUN_0019c100(void);
extern void FUN_0019be10(int);
extern void FUN_0014bc30(int);
extern void FUN_001a58d0(void);
extern void FUN_0015e0a0(int);

/* FUN_0015dc30 0x15DC30, 1136 bytes */
void FUN_0015dc30(int p)
{
    int h;
    char buf1[76];
    char buf2[32];
    int i;
    short n;

    switch (g_9b4130) {
    case 0:
        FUN_0015e9e0();
        fillFloatRamp(1, 100, 0.0f, 0.5f);
        g_9b4130++;
    case 1:
        h = FUN_0018e750(s_3dd360);
        g_9b4110 = FUN_001983b0(h);
        FUN_0018f420(&h);
        FUN_001297c8(buf1, s_3dd370, g_stageId);
        h = FUN_0018e750(buf1);
        g_9b4114 = FUN_001983b0(h);
        FUN_0018f420(&h);
        FUN_001297c8(buf2, s_3dd380, g_9b4174);
        h = FUN_0018e750(buf2);
        g_9b4118 = FUN_001983b0(h);
        FUN_0018f420(&h);
        FUN_001297c8(buf2, s_3dd3a0, g_9b4173);
        h = FUN_0018e750(buf2);
        g_9b411c = FUN_001983b0(h);
        FUN_0018f420(&h);
        FUN_001297c8(buf2, s_3dd3c0, g_9b4172);
        h = FUN_0018e750(buf2);
        g_9b4120 = FUN_001983b0(h);
        FUN_0018f420(&h);
        g_9b4130++;
        break;
    case 2:
        g_9b4480 = 0;
        g_9b4188 = g_9b4110;
        n = 0;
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
        FUN_003036d0(s_360d70);
        FUN_00197ff0();
        g_9b4130++;
        break;
    case 3:
        if (FUN_003036a0()) {
            FUN_00322030();
            FUN_0018f460();
            g_9b4130++;
        }
        break;
    case 4:
        if (FUN_0018f4b0(s_361ce8, 1)) {
            int *q = g_9bbb70;
            i = 0;
            do {
                FUN_003221b0(*q, 0, s_360d70, s_360d80, s_360f90, 0, 0);
                q++;
            } while (++i == 0);
            FUN_0018f460();
            g_9b4130++;
        }
        break;
    case 5:
        if (FUN_0018f4b0(s_361cf0, 1)) {
            g_9b4108 = g_9bbb70[0];
            FUN_0018f460();
            g_9b4130++;
        }
        break;
    case 6:
        FUN_0019b970();
        g_9b4130++;
    case 7:
        if (FUN_0019c100() == 1)
            g_9b4130++;
        break;
    case 8:
        FUN_0019be10(0);
        g_9b4130++;
    case 9:
        if (FUN_0019c100() == 1)
            g_9b4130++;
        break;
    case 10:
        FUN_0014bc30(1);
        g_9b4130 = 0;
        FUN_001a58d0();
        scene_change(FUN_0015e0a0, p);
        break;
    }
}
