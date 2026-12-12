#include "symbols.h"

extern void FUN_00127120(void *, void *, int);
extern unsigned short pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void *);
extern unsigned short g_1dfbe96;
extern unsigned short g_1dfbe94;

/* net_recentAddToList 0x34AF70, 288 bytes */
/* desc: Marks the recent entry as registered and copies its name into the free slot of the chosen list. */
void net_recentAddToList(void)
{
    struct Ent34 *t;
    int q;
    int i = g_1dfbe96;
    q = (i + 20) / 20;
    i = (i % 20) * 34;
    ((unsigned char *)(i + (int)g_3d4098))[1] |= q;
    if (q == 2)
        t = g_9bece0 + g_1dfbe94;
    else
        t = g_9bef90 + g_1dfbe94;
    FUN_00127120(t, g_3d4098 + i + 2, 32);
}

void FUN_0034b030(void)
{
    if (pad_readButtons(3, 0, 0) & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        task_setOrCreate(net_recentListSelectDraw, 1);
        FUN_002099d0(net_recentListSelectLoop);
    }
}
