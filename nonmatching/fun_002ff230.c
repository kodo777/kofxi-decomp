/* NON-MATCHING best attempt: best 95.7%: FUN_002ff250 nested switch(b) order -1,0,-2,default matches layout; remaining diff is a0/a1 arg-setup order in the c!=2 and default calls to FUN_002fe0d0 (target sets a1 first, a0 in delay slot) and tail jump targets */
#include "symbols.h"

extern unsigned char g_1cb0c20;
extern void FUN_002fe0d0(int a, void (*cb)(void));
extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002099d0(void (*f)(void));
extern void FUN_002ff250(void);
extern void FUN_002ff3d0(void);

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
    while (1) {
        FUN_0011ee38(0, 0, &c, 0, &d);
        FUN_0011ed18(0, 0, &b);
        if (c != 2) {
            g_1cb0c20 = 1;
            FUN_002fe0d0(16, FUN_002ff230);
            return;
        }
        switch (b) {
        case -1:
            if (g_1cb0c20 != 0) {
                FUN_002fe270(35, FUN_002ff250, 0);
                return;
            }
            g_1cb0c20 = 1;
        case 0:
            if (d == 0) {
                i++;
                if (i < 5) {
                    continue;
                }
                FUN_002fe0d0(15, FUN_002ff230);
            } else {
                FUN_002099d0(FUN_002ff3d0);
            }
            return;
        case -2:
            if (g_1cb0c20 != 0) {
                FUN_002fe270(35, FUN_002ff250, 0);
                return;
            }
            g_1cb0c20 = 1;
            break;
        default:
            FUN_002fe0d0(16, FUN_002ff230);
            return;
        }
    }
    FUN_002fe0d0(15, FUN_002ff230);
}
