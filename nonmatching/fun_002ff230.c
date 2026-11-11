/* NON-MATCHING best attempt: best 95.7%: explicit returns in both case-0 arms fixed the case-0 b-chain. Left: (1) c!=2 call FUN_002fe0d0(16,..): target puts li a0 in the delay slot, ours puts addiu a1 there; a cb local and (g=1,16) comma-arg changed nothing. (2) case -2: target's then-branch goes through a b-chain (b ->b end) before default, and default's lui a1 is hoisted into the dispatch b delay slot; ours goes straight to end with nop in the delay. if/else+continue+break gives the same code as if-return. Not tried: goto labels, a do/while(0) around case -2, other switch shapes for -2/default */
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
            FUN_002fe0d0((g_1cb0c20 = 1, 16), FUN_002ff230);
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
                return;
            } else {
                FUN_002099d0(FUN_002ff3d0);
                return;
            }
        case -2:
            if (g_1cb0c20 != 0) {
                FUN_002fe270(35, FUN_002ff250, 0);
            } else {
                g_1cb0c20 = 1;
                continue;
            }
            break;
        default:
            FUN_002fe0d0(16, FUN_002ff230);
            break;
        }
        return;
    }
}
