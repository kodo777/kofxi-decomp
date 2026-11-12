#include "symbols.h"

extern unsigned char g_4155c0;
extern int g_4155e4;
extern int g_4155f8;
extern int g_415604;
extern int s_35c430[];
extern char s_35c438[];
extern void fillFloatRamp(unsigned short lo, unsigned short hi, float a, float b);
extern int FUN_0018e750();
extern int FUN_001983b0();
extern void FUN_0018f420();
extern int FUN_0018f4b0();
extern void FUN_003225e0();
extern void FUN_00322030();
extern int FUN_003036a0();
extern void FUN_003036d0();
extern void FUN_00130360(int);

/* FUN_00130180 0x130180, 480 bytes */
void FUN_00130180(int arg)
{
    int tmp;
    int i;

    switch (g_4155c0) {
    case 0:
        fillFloatRamp(1, 100, 0.0f, 0.5f);
        g_4155c0++;
    case 1:
        for (i = 0; i < 2; i++) {
            tmp = FUN_0018e750(s_35c430[i]);
            g_4155e0[i] = FUN_001983b0(tmp);
            FUN_0018f420(&tmp);
        }
    case 2:
        g_4155f8 = g_4155e0[0];
        g_415604 = g_4155e4;
        g_4155c0++;
        break;
    case 3:
        FUN_003036d0(s_35c428);
        g_4155c0++;
        break;
    case 4:
        if (FUN_003036a0()) {
            g_4155c0++;
            FUN_00197ff0();
            FUN_0018f460();
            FUN_00322030();
        }
        break;
    case 5:
        if (FUN_0018f4b0(s_35c438, 1)) {
            i = 0;
            do {
                FUN_003225e0(g_9bbb70[i], 0, s_35c428, 0, 0);
            } while (++i == 0);
            FUN_0018f460();
            g_4155c0 = 0;
            scene_change(FUN_00130360, arg);
        }
        break;
    }
}
