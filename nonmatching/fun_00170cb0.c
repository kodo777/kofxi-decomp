/* NON-MATCHING best attempt: interrupted run, never verified */
#include "symbols.h"

extern int g_9b4850, g_9b4858, g_9b4860, g_9b4870, g_9b4874, g_9b4888, g_9b4894;
extern int g_363418, g_36341c;
extern float g_3635c8;
extern char s_363420[], s_363340[], s_363350[];
extern int FUN_0018e750(int a);
extern int FUN_001983b0(int a);
extern void FUN_0018f420(int *p);
extern int FUN_0018f4b0(float *p, int n);
extern void FUN_00197ff0(void);
extern void FUN_00322030();
extern int FUN_003036a0(void);
extern void FUN_003036d0(char *s);
extern void FUN_003221b0(int a, int b, char *c, char *d, char *e, int f, int g);
extern void FUN_00170ec0(int p);

/* FUN_00170cb0 0x170CB0, 528 bytes */
void FUN_00170cb0(int p)
{
    float f;
    int tmp;

    f = g_3635c8;
    switch (g_9b4850) {
    case 0:
        g_9b4870 = 0;
        g_9b4874 = 0;
        FUN_00322030(&f);
        g_9b4860 = 0x14;
        g_9b4858 = 0;
        g_9b4850 = 0x10;
    case 0x10:
        tmp = FUN_0018e750(g_363418);
        g_9b4870 = FUN_001983b0(tmp);
        FUN_0018f420(&tmp);
        g_9b4850 = 0x11;
        return;
    case 0x11:
        tmp = FUN_0018e750(g_36341c);
        g_9b4874 = FUN_001983b0(tmp);
        FUN_0018f420(&tmp);
        g_9b4850 = 0x20;
        return;
    case 0x20:
        g_9b4888 = g_9b4870;
        g_9b4894 = g_9b4874;
        g_9b4850 = 0x21;
    case 0x21:
        FUN_003036d0(s_363420);
        FUN_00197ff0();
        g_9b4850 = 0x22;
        g_9bbb70[0] = 0;
        g_9bbb70[1] = 0;
        g_9bbb70[2] = 0;
        return;
    case 0x22:
        if (FUN_003036a0() != 0) {
            g_9b4850 = 0x30;
        }
        return;
    case 0x30:
        if (FUN_0018f4b0(&f, 1) != 0) {
            FUN_003221b0(g_9bbb70[0], 0, s_363420, s_363340, s_363350, 0, 0);
            g_9b4850 = 0;
            FUN_0018f460();
            scene_change(FUN_00170ec0, p);
        }
        return;
    }
}
