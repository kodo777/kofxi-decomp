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
extern void FUN_00322030(float *);
extern int FUN_0018e750(int);
extern int FUN_001983b0(int);
extern void FUN_0018f420(int *);
extern void FUN_003036d0(char *);
extern void FUN_00197ff0(void);
extern int FUN_003036a0(float *);
extern int FUN_0018f4b0(float *, int);
extern void FUN_003221b0(int, int, char *, char *, char *, int, int);
extern void FUN_0014bc30(int);
extern void FUN_003290f0(void);

/* FUN_00328f50 0x328F50, 416 bytes */
void FUN_00328f50(int arg)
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
        FUN_00322030(p);
        g_1dcf058 = 16;
    case 16:
        v = FUN_0018e750(g_3d1610);
        g_1dcf080 = FUN_001983b0(v);
        FUN_0018f420(&v);
        g_1dcf058 = 32;
        return;
    case 32:
        g_1dcf078 = g_1dcf080;
        g_1dcf058 = 33;
    case 33:
        FUN_003036d0(s_3d1618);
        FUN_00197ff0();
        FUN_0018f460();
        g_1dcf058 = 34;
        return;
    case 34:
        if (FUN_003036a0(p) != 0) {
            g_1dcf058 = 48;
        }
        break;
    case 48:
        if (FUN_0018f4b0(p, 1) != 0) {
            FUN_003221b0(g_9bbb70[0], 0, s_3d1618, s_3d0e00, s_3d0e10, 0, 0);
            g_1dcf058 = 0;
            FUN_0018f460();
            scene_change((SceneFn)FUN_003290f0, arg);
            FUN_0014bc30(3);
        }
        return;
    }
}
