/* NON-MATCHING best attempt: best 98.1%: switch(st){case0;case1} with shared trailing call; only diff is one extra 'li a1,7' (target hoists it into beqzl delay slot only, ours duplicates it in the body). if/else chains 86-94%, chained assign 97.8%. */
#include "symbols.h"

extern unsigned char g_1dfbed2;
extern unsigned char g_1dfbf15;
extern unsigned char g_1dfbf16;
extern int g_1dfbeec;
extern unsigned char *FUN_0018a040();
extern void obj_dispatchFlagHandlers();
extern void FUN_00354160();

/* FUN_003579c0 0x3579C0, 288 bytes */
void FUN_003579c0(void)
{
    unsigned char st = g_1dfbed2;
    switch (st) {
    case 0:
        g_1dfbf15 = 7;
        g_1dfbf16 = 7;
        g_1dfbeec = 2;
        g_1dfbed2 = st + 1;
        break;
    case 1:
        if (g_sceneId == 0x303) {
            unsigned char *o = FUN_0018a040(g_9e9720 ^ 1);
            if (o[0xf7] == 0) {
                obj_dispatchFlagHandlers(o, 0x5000000);
            }
            *(int *)((char *)&g_sides[0].i38 + (g_9e9720 ^ 1) * 0x248) = 0x230;
            *(int *)((char *)&g_sides[0].i3c + (g_9e9720 ^ 1) * 0x248) = 0xE0;
            *(short *)((char *)&g_sides[0] + 0x15a + g_9e9720 * 0x248) = -1;
        } else {
            return;
        }
        break;
    }
    FUN_00354160();
}
