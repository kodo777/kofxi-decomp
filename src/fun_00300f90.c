#include "symbols.h"
extern void FUN_002fda10(void);
extern void FUN_002fda30(void);
extern void FUN_002fda50(void);

extern void FUN_0011ee38(int, int, int *, int, int *);
extern void FUN_002099d0(void (*)(void));
extern volatile unsigned char g_1cb0c20;

/* net_checkMemoryCard 0x300F90, 384 bytes */
/* desc: Queries the memory card with retries and error prompts, then leaves the message flow. */
void net_checkMemoryCard(void)
{
    int a;
    int b;
    int c;
    int i = 0;

    sys_setMemoryLayout(2);
    g_9e9728 = 1;
    for (;;) {
        FUN_0011ee38(0, 0, &a, 0, &b);
        FUN_0011ed18(0, 0, &c);
        if (a != 2) {
            g_1cb0c20 = 1;
            menu_showMessageConfirm(0x10, (void (*)(void))(int)FUN_002fda50);
            return;
        }
        switch (c) {
        case -1:
            if (g_1cb0c20 != 0) {
                menu_showChoiceDefaultFirst(0x25, (void (*)(void))(int)net_checkMemoryCard, (void (*)(void))(int)FUN_002fda30);
                return;
            }
            g_1cb0c20 = 1;
        case 0:
            if (b == 0) {
                if (++i < 5)
                    continue;
                FUN_002099d0(FUN_002fda10);
                return;
            }
            FUN_002099d0(FUN_002fda10);
            return;
        case -2:
            if (g_1cb0c20 != 0) {
                menu_showChoiceDefaultFirst(0x25, (void (*)(void))(int)FUN_002fda10, (void (*)(void))(int)FUN_002fda30);
            } else {
                g_1cb0c20 = 1;
                continue;
            }
            return;
        default:
            FUN_002099d0(FUN_002fda10);
            return;
        }
    }
}
