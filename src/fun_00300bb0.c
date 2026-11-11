#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_002fda70(void);
extern void FUN_002fe0d0(int a, void (*cb)(void));
extern void FUN_003008e0(int a, void (*cb)(void));
extern void FUN_00300d40(void);
extern unsigned char g_1cb0c20;

#define FP(f) ((void (*)(void))(int)(f))

/* FUN_00300bb0 0x300BB0, 400 bytes */
void FUN_00300bb0(void)
{
    int a, b, c;
    int i = 0;

    FUN_001a4610(2);
    g_9e9728 = 1;
    do {
        FUN_0011ee38(0, 0, &a, 0, &b);
        FUN_0011ed18(0, 0, &c);
        if (a != 2) {
            g_1cb0c20 = 1;
            FUN_002fe0d0(16, FP(FUN_002fda70));
            return;
        }
        switch (c) {
        case -1:
            if (g_1cb0c20 != 0) {
                FUN_002fe1b0(36, FP(FUN_00300bb0), FP(FUN_002fda70));
                return;
            } else {
                g_1cb0c20 = 1;
            }
        case 0:
            if (b == 0) {
                i++;
                if (i < 5)
                    continue;
                FUN_003008e0(24, FP(FUN_002fda70));
                return;
            }
            FUN_002099d0(FUN_00300d40);
            return;
        case -2:
            if (g_1cb0c20 != 0) {
                FUN_002fe1b0(36, FP(FUN_00300bb0), FP(FUN_002fda70));
            } else {
                g_1cb0c20 = 1;
                continue;
            }
            return;
        default:
            FUN_003008e0(16, FP(FUN_002fda70));
            return;
        }
    } while (1);
}
