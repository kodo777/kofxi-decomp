#include "symbols.h"
extern void FUN_002fda70(void);

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002099d0(void (*fn)(void));
extern unsigned char g_1cb0c20;

#define FP(f) ((void (*)(void))(int)(f))

/* net_kddiCheckCard 0x300BB0, 400 bytes */
/* desc: Queries the memory card with retries before looking for the KDDI file. */
void net_kddiCheckCard(void)
{
    int a, b, c;
    int i = 0;

    sys_setMemoryLayout(2);
    g_9e9728 = 1;
    do {
        FUN_0011ee38(0, 0, &a, 0, &b);
        FUN_0011ed18(0, 0, &c);
        if (a != 2) {
            g_1cb0c20 = 1;
            menu_showMessageConfirm(16, FP(FUN_002fda70));
            return;
        }
        switch (c) {
        case -1:
            if (g_1cb0c20 != 0) {
                menu_showChoiceDefaultFirst(36, FP(net_kddiCheckCard), FP(FUN_002fda70));
                return;
            } else {
                g_1cb0c20 = 1;
            }
        case 0:
            if (b == 0) {
                i++;
                if (i < 5)
                    continue;
                net_kddiShowMessageConfirm(24, FP(FUN_002fda70));
                return;
            }
            FUN_002099d0(net_kddiCheckFile);
            return;
        case -2:
            if (g_1cb0c20 != 0) {
                menu_showChoiceDefaultFirst(36, FP(net_kddiCheckCard), FP(FUN_002fda70));
            } else {
                g_1cb0c20 = 1;
                continue;
            }
            return;
        default:
            net_kddiShowMessageConfirm(16, FP(FUN_002fda70));
            return;
        }
    } while (1);
}
