#include "symbols.h"

extern unsigned short net_findNameOrFreeSlot(void *a, void *b, int c);
extern void net_loadMessageFile(int a);
extern void FUN_002099d0(void *p);
extern void D_343FF0(void);
extern void D_344000(void);
extern volatile unsigned short g_1dfbe94;
extern unsigned short g_1dfbe96;

/* net_recentToggleRegistration 0x34ACB0, 528 bytes */
/* desc: Removes a recent entry from the chosen list or prompts to add it, with errors when full. */
void net_recentToggleRegistration(void)
{
    int s0, idx, s1;
    unsigned char *p;
    unsigned char *q;
    s0 = (g_1de4378 + 20) / 20;
    g_1dfbe96 = 0;
    idx = g_1de4378 % 20;
    if (s0 == 2) {
        s1 = idx * 34;
        g_1dfbe94 = net_findNameOrFreeSlot(g_9bece0, g_3d4098 + s1 + 2, g_1de4378);
    } else {
        s1 = idx * 34;
        g_1dfbe94 = net_findNameOrFreeSlot(g_9bef90, g_3d4098 + s1 + 2, g_1de4378);
    }
    if (g_1dfbe94 == 0xFF) {
        if (s0 == 2) {
            net_loadMessageFile(0x43);
        } else {
            net_loadMessageFile(0x42);
        }
        task_setOrCreate(D_343FF0, 1);
        FUN_002099d0(FUN_0034b030);
        return;
    }
    p = (unsigned char *)(s1 + (int)g_3d4098) + 1;
    if (s0 & p[0]) {
        p[0] ^= s0;
        if (s0 == 2) {
            q = g_9bece0[g_1dfbe94].b;
        } else {
            q = g_9bef90[g_1dfbe94].b;
        }
        FUN_001272d8(q, 0xFF, 0x20);
    } else {
        if (s0 == 2) {
            net_loadMessageFile(0x41);
        } else {
            net_loadMessageFile(0x40);
        }
        g_1dfbe96 = g_1de4378;
        g_1de4378 = 1;
        task_setOrCreate(D_344000, 1);
        FUN_002099d0(net_recentAddConfirmLoop);
    }
}
