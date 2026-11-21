#include "symbols.h"

extern unsigned char g_1cb0c20;
extern void FUN_002fe0d0(int a, void (*cb)(void));
extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002099d0(void (*f)(void));
extern void FUN_002ff250(void);
extern void FUN_002ff3d0(void);

#define FP(f) ((void (*)(void))(int)(f))

/* FUN_002ff230 0x2FF230, 32 bytes */
void FUN_002ff230(void)
{
    FUN_002fe270(34, FUN_002ff250, 0);
}

/* FUN_002ff250 0x2FF250 */
void FUN_002ff250(void)
{
    int i;
    int c;
    int d;
    int b;

    i = 0;
    do {
        FUN_0011ee38(0, 0, &c, 0, &d);
        FUN_0011ed18(0, 0, &b);
        if (c != 2) {
            g_1cb0c20 = 1;
            FUN_002fe0d0(16, FP(FUN_002ff230));
            return;
        }
        switch (b) {
        case -1:
            if (g_1cb0c20 != 0) {
                FUN_002fe270(35, FUN_002ff250, 0);
                return;
            } else {
                g_1cb0c20 = 1;
            }
        case 0:
            if (d == 0) {
                i++;
                if (i < 5)
                    continue;
                FUN_002fe0d0(15, FUN_002ff230);
                return;
            }
            FUN_002099d0(FUN_002ff3d0);
            return;
        case -2:
            if (g_1cb0c20 != 0) {
                FUN_002fe270(35, FUN_002ff250, 0);
            } else {
                g_1cb0c20 = 1;
                continue;
            }
            return;
        default:
            FUN_002fe0d0(16, FP(FUN_002ff230));
            return;
        }
    } while (1);
}
