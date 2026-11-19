/* NON-MATCHING best attempt: best 98.6%: only diff is still the dead 'li a1,7' left at the start of the case 0 body (target has it only in the beqzl delay slot; register names a4-a7 vs t0-t3 are equal encodings). Tried without effect on the li (6 more): explicit default:, nested if/else (s!=1 then s==0: gives bnez, 94.9%), chained b45=b46=7 (swaps the sb, 98.3%), if(1){..} goto end, int local s with step=s+1. Finding: listing case 1 before case 0 in the source DOES drop the dead li (280 bytes) but lays the bodies out in source order (62.9%), so the dead copy is kept only when case 0's body directly follows the 'b default' of the dispatch. Untried: permuter, case 0 body via goto to a label placed after case 1 source-wise, switch on a char/short-typed expression. */
#include "symbols.h"
#include "challenge.h"

extern unsigned char *FUN_0018a040();
extern void obj_dispatchFlagHandlers();
extern void FUN_00354160();

typedef struct {
    char pad[0x15a];
    short s15a;
} SideX;

/* FUN_003579c0 0x3579C0, 288 bytes */
void FUN_003579c0(void)
{
    int s = (*(unsigned char *)&g_challenge.step);
    switch (s) {
    case 0:
        g_challenge.b45 = 7;
        g_challenge.b46 = 7;
        (*(int *)&g_challenge.w1c) = 2;
        (*(unsigned char *)&g_challenge.step) = s + 1;
        break;
    case 1:
        if (g_sceneId == 0x303) {
            unsigned char *o = FUN_0018a040(g_9e9720 ^ 1);
            if (o[0xf7] == 0) {
                obj_dispatchFlagHandlers(o, 0x5000000);
            }
            *(int *)((char *)&g_sides[0].i38 + (g_9e9720 ^ 1) * 0x248) = 0x230;
            *(int *)((char *)&g_sides[0].i3c + (g_9e9720 ^ 1) * 0x248) = 0xE0;
            *(short *)((char *)&((SideX *)g_sides)->s15a + g_9e9720 * 0x248) = -1;
        } else {
            return;
        }
        break;
    }
    FUN_00354160();
}
