#include "symbols.h"

extern int g_1dfbe88;
extern int pad_readButtons(int, int, int, int);
extern void FUN_0014e3f0(int, int);
extern void net_startScreenExit(void *);
extern void FUN_002099d0(void *, int);
extern unsigned char g_3d6f60[];
extern unsigned char g_3d6f68[];

/* net_listEditLoop 0x349BA0, 384 bytes */
/* desc: Edit popup for a list entry that changes its category byte or asks to delete it. */
void net_listEditLoop(void)
{
    struct Ent34 *e;
    int m, c, n;
    unsigned s;
    if (g_1dfbe88 == 1) e = g_9bef90; else e = g_9bece0;
    m = g_1de4378 % 20;
    c = g_1de4378 / 20;
    s = pad_readButtons(3, 2, 0, g_1de4378) & 0xffff;
    if (s & 0x80) {
        FUN_0014e3f0(0x125, 0);
        c = g_3d6f60[c];
    } else if (s & 0x20) {
        FUN_0014e3f0(0x125, 0);
        c = g_3d6f68[c];
    }
    n = m + c * 20;
    g_1de4378 = n;
    if (s & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        if (c == 3) net_startScreenExit((void *)net_listDeleteConfirmInit);
        else e[m].b[0x20] = c - 1;
    } else if (s & 0x4000) {
        g_1de4378 = m;
        FUN_002099d0((void *)net_listSelectLoop, n);
    }
}
